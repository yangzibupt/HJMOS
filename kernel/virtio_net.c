// virtio-net 网卡驱动，参考 xv6 virtio-blk 实现
#include "virtio.h"
#include "scheduler.h"
#include "proc.h"

// 网卡 MMIO 寄存器访问
#define NR(r) ((volatile uint32 *)(VIRTIO1 + (r)))

// 软件接收环大小
#define NET_RECV_RING_SIZE 16

struct net_recv_slot {
  uint32 len;
  uint8  data[NET_BUF_SIZE - VIRTIO_NET_HDR_SIZE];
};

// rx 队列 — pages 为第一个成员，结构体页对齐，保证 pages 页对齐
static struct net_rx {
  char pages[2 * PGSIZE]; // desc + avail 在第一页，used 在第二页
  struct virtq_desc      *desc;
  struct virtq_avail_net *avail;
  struct virtq_used_net  *used;
  char free[NET_NUM];
  uint16 used_idx;
} __attribute__((aligned(PGSIZE))) net_rx;

// tx 队列 — 同上
static struct net_tx {
  char pages[2 * PGSIZE];
  struct virtq_desc      *desc;
  struct virtq_avail_net *avail;
  struct virtq_used_net  *used;
  char free[NET_NUM];
  uint16 used_idx;
  char status[NET_NUM]; // 1=pending, 0=done
} __attribute__((aligned(PGSIZE))) net_tx;

// 预分配的 rx 缓冲区（每个包含 hdr + payload）
static char rx_bufs[NET_NUM][NET_BUF_SIZE] __attribute__((aligned(4)));

// tx 缓冲区
static struct virtio_net_hdr tx_hdrs[NET_NUM];
static char tx_bufs[NET_NUM][NET_BUF_SIZE] __attribute__((aligned(4)));

// 软件接收环
static struct net_recv_slot recv_ring[NET_RECV_RING_SIZE];
static int recv_ring_head;
static int recv_ring_tail;
static spinlock_t recv_ring_lock;

static spinlock_t net_lock;

void virtio_net_init(void)
{
  uint32 status = 0;

  init_lock(&net_lock);
  init_lock(&recv_ring_lock);
  recv_ring_head = 0;
  recv_ring_tail = 0;

  // 验证设备身份
  if (*NR(VIRTIO_MMIO_MAGIC_VALUE) != 0x74726976 ||
      *NR(VIRTIO_MMIO_VERSION) != 1 ||
      *NR(VIRTIO_MMIO_DEVICE_ID) != 1 ||
      *NR(VIRTIO_MMIO_VENDOR_ID) != 0x554d4551)
  {
    panic("could not find virtio net");
  }

  // 状态握手
  status |= VIRTIO_CONFIG_S_ACKNOWLEDGE;
  *NR(VIRTIO_MMIO_STATUS) = status;

  status |= VIRTIO_CONFIG_S_DRIVER;
  *NR(VIRTIO_MMIO_STATUS) = status;

  // 特性协商：关闭所有高级特性
  uint64 features = *NR(VIRTIO_MMIO_DEVICE_FEATURES);
  features &= ~(1 << VIRTIO_NET_F_CSUM);
  features &= ~(1 << VIRTIO_NET_F_GUEST_CSUM);
  features &= ~(1 << VIRTIO_NET_F_GSO);
  features &= ~(1 << VIRTIO_NET_F_MRG_RXBUF);
  features &= ~(1 << VIRTIO_NET_F_STATUS);
  features &= ~(1 << VIRTIO_F_ANY_LAYOUT);
  features &= ~(1 << VIRTIO_RING_F_EVENT_IDX);
  features &= ~(1 << VIRTIO_RING_F_INDIRECT_DESC);
  *NR(VIRTIO_MMIO_DRIVER_FEATURES) = features;
  status |= VIRTIO_CONFIG_S_FEATURES_OK;
  *NR(VIRTIO_MMIO_STATUS) = status;

  // 设备就绪
  status |= VIRTIO_CONFIG_S_DRIVER_OK;
  *NR(VIRTIO_MMIO_STATUS) = status;

  *NR(VIRTIO_MMIO_GUEST_PAGE_SIZE) = PGSIZE;

  // ========== 初始化 Queue 0 (rx) ==========
  *NR(VIRTIO_MMIO_QUEUE_SEL) = 0;
  uint32 max = *NR(VIRTIO_MMIO_QUEUE_NUM_MAX);
  if (max == 0)
    panic("virtio net has no queue 0");
  if (max < NET_NUM)
    panic("virtio net rx queue too short");
  *NR(VIRTIO_MMIO_QUEUE_NUM) = NET_NUM;
  memset(net_rx.pages, 0, sizeof(net_rx.pages));
  *NR(VIRTIO_MMIO_QUEUE_PFN) = ((uint64)net_rx.pages) >> PGSHIFT;

  net_rx.desc  = (struct virtq_desc *)net_rx.pages;
  net_rx.avail = (struct virtq_avail_net *)(net_rx.pages + NET_NUM * sizeof(struct virtq_desc));
  net_rx.used  = (struct virtq_used_net *)(net_rx.pages + PGSIZE);

  // 预填充所有 rx 描述符
  for (int i = 0; i < NET_NUM; i++) {
    net_rx.desc[i].addr  = (uint64)rx_bufs[i];
    net_rx.desc[i].len   = NET_BUF_SIZE;
    net_rx.desc[i].flags = VRING_DESC_F_WRITE;
    net_rx.desc[i].next  = 0;
    net_rx.avail->ring[i] = i;
    net_rx.free[i] = 0; // 被 device 使用
  }
  net_rx.avail->idx = NET_NUM;
  net_rx.used_idx = 0;
  __sync_synchronize();
  *NR(VIRTIO_MMIO_QUEUE_NOTIFY) = 0;

  // ========== 初始化 Queue 1 (tx) ==========
  *NR(VIRTIO_MMIO_QUEUE_SEL) = 1;
  max = *NR(VIRTIO_MMIO_QUEUE_NUM_MAX);
  if (max == 0)
    panic("virtio net has no queue 1");
  if (max < NET_NUM)
    panic("virtio net tx queue too short");
  *NR(VIRTIO_MMIO_QUEUE_NUM) = NET_NUM;
  memset(net_tx.pages, 0, sizeof(net_tx.pages));
  *NR(VIRTIO_MMIO_QUEUE_PFN) = ((uint64)net_tx.pages) >> PGSHIFT;

  net_tx.desc  = (struct virtq_desc *)net_tx.pages;
  net_tx.avail = (struct virtq_avail_net *)(net_tx.pages + NET_NUM * sizeof(struct virtq_desc));
  net_tx.used  = (struct virtq_used_net *)(net_tx.pages + PGSIZE);

  for (int i = 0; i < NET_NUM; i++) {
    net_tx.free[i] = 1;
    net_tx.status[i] = 0;
  }
  net_tx.used_idx = 0;
}

// 分配一个 tx 描述符
static int alloc_tx_desc(void)
{
  for (int i = 0; i < NET_NUM; i++) {
    if (net_tx.free[i]) {
      net_tx.free[i] = 0;
      return i;
    }
  }
  return -1;
}

// 释放一个 tx 描述符
static void free_tx_desc(int i)
{
  if (i >= NET_NUM)
    panic("free_tx_desc");
  if (net_tx.free[i])
    panic("free_tx_desc already free");
  net_tx.desc[i].addr  = 0;
  net_tx.desc[i].len   = 0;
  net_tx.desc[i].flags = 0;
  net_tx.desc[i].next  = 0;
  net_tx.free[i] = 1;
  wakeup(&net_tx.free[0]);
}

// 释放 tx 描述符链
static void free_tx_chain(int i)
{
  while (1) {
    int flags = net_tx.desc[i].flags;
    int nxt = net_tx.desc[i].next;
    free_tx_desc(i);
    if (flags & VRING_DESC_F_NEXT)
      i = nxt;
    else
      break;
  }
}

int virtio_net_send(const uint8 *data, uint32 len)
{
  if (len > 1500)
    return -1;

  acquire_lock(&net_lock);

  // 分配 2 个 tx 描述符
  int idx[2];
  while (1) {
    idx[0] = alloc_tx_desc();
    if (idx[0] < 0) {
      sleep(&net_tx.free[0], &net_lock);
      continue;
    }
    idx[1] = alloc_tx_desc();
    if (idx[1] < 0) {
      free_tx_desc(idx[0]);
      sleep(&net_tx.free[0], &net_lock);
      continue;
    }
    break;
  }

  // 拷贝数据到 tx 缓冲区
  memset(&tx_hdrs[idx[0]], 0, sizeof(struct virtio_net_hdr));
  memmove(tx_bufs[idx[1]], data, len);

  // 描述符 0: virtio_net_hdr
  net_tx.desc[idx[0]].addr  = (uint64)&tx_hdrs[idx[0]];
  net_tx.desc[idx[0]].len   = VIRTIO_NET_HDR_SIZE;
  net_tx.desc[idx[0]].flags = VRING_DESC_F_NEXT;
  net_tx.desc[idx[0]].next  = idx[1];

  // 描述符 1: 数据
  net_tx.desc[idx[1]].addr  = (uint64)tx_bufs[idx[1]];
  net_tx.desc[idx[1]].len   = len;
  net_tx.desc[idx[1]].flags = 0;
  net_tx.desc[idx[1]].next  = 0;

  // 标记未完成
  net_tx.status[idx[0]] = 1;

  // 提交到 avail 环
  net_tx.avail->ring[net_tx.avail->idx % NET_NUM] = idx[0];
  __sync_synchronize();
  net_tx.avail->idx += 1;
  __sync_synchronize();

  // 通知设备
  *NR(VIRTIO_MMIO_QUEUE_NOTIFY) = 1;

  // 等待完成
  while (net_tx.status[idx[0]] == 1) {
    sleep(&net_tx.status[idx[0]], &net_lock);
  }

  free_tx_chain(idx[0]);
  release_lock(&net_lock);
  return len;
}

int virtio_net_recv(uint8 *data, uint32 *len)
{
  acquire_lock(&recv_ring_lock);
  if (recv_ring_head == recv_ring_tail) {
    release_lock(&recv_ring_lock);
    return 0; // 无数据
  }
  struct net_recv_slot *slot = &recv_ring[recv_ring_tail];
  *len = slot->len;
  memmove(data, slot->data, *len);
  recv_ring_tail = (recv_ring_tail + 1) % NET_RECV_RING_SIZE;
  release_lock(&recv_ring_lock);
  return *len;
}

void virtio_net_intr(void)
{
  acquire_lock(&net_lock);

  // 确认中断
  *NR(VIRTIO_MMIO_INTERRUPT_ACK) = *NR(VIRTIO_MMIO_INTERRUPT_STATUS) & 0x3;
  __sync_synchronize();

  // 处理 rx used 环（Queue 0）
  while (net_rx.used_idx != net_rx.used->idx) {
    __sync_synchronize();
    int id = net_rx.used->ring[net_rx.used_idx % NET_NUM].id;
    uint32 total_len = net_rx.used->ring[net_rx.used_idx % NET_NUM].len;

    // 跳过 virtio_net_hdr，提取实际数据包
    uint32 pkt_len = total_len - VIRTIO_NET_HDR_SIZE;
    if (pkt_len > 0 && pkt_len <= (NET_BUF_SIZE - VIRTIO_NET_HDR_SIZE)) {
      acquire_lock(&recv_ring_lock);
      int next_head = (recv_ring_head + 1) % NET_RECV_RING_SIZE;
      if (next_head != recv_ring_tail) {
        struct net_recv_slot *slot = &recv_ring[recv_ring_head];
        slot->len = pkt_len;
        memmove(slot->data, rx_bufs[id] + VIRTIO_NET_HDR_SIZE, pkt_len);
        recv_ring_head = next_head;
      }
      release_lock(&recv_ring_lock);
    }

    // 重新填充 rx 描述符
    net_rx.desc[id].addr  = (uint64)rx_bufs[id];
    net_rx.desc[id].len   = NET_BUF_SIZE;
    net_rx.desc[id].flags = VRING_DESC_F_WRITE;
    net_rx.desc[id].next  = 0;
    net_rx.avail->ring[net_rx.avail->idx % NET_NUM] = id;
    __sync_synchronize();
    net_rx.avail->idx += 1;
    __sync_synchronize();

    net_rx.used_idx++;
  }
  *NR(VIRTIO_MMIO_QUEUE_NOTIFY) = 0;

  // 处理 tx used 环（Queue 1）
  while (net_tx.used_idx != net_tx.used->idx) {
    __sync_synchronize();
    int id = net_tx.used->ring[net_tx.used_idx % NET_NUM].id;
    net_tx.status[id] = 0;
    wakeup(&net_tx.status[id]);
    net_tx.used_idx++;
  }

  release_lock(&net_lock);
}

// 打印网卡状态信息（供 debug 系统调用使用）
void virtio_net_info(void)
{
  acquire_lock(&net_lock);
  myprintf("NET: rx used_idx=%d avail_idx=%d\n",
           net_rx.used_idx, net_rx.avail->idx);
  myprintf("NET: tx used_idx=%d avail_idx=%d\n",
           net_tx.used_idx, net_tx.avail->idx);
  int fill = 0;
  if (recv_ring_head >= recv_ring_tail)
    fill = recv_ring_head - recv_ring_tail;
  else
    fill = NET_RECV_RING_SIZE - recv_ring_tail + recv_ring_head;
  myprintf("NET: recv_ring fill=%d/%d\n", fill, NET_RECV_RING_SIZE);
  // 打印 MAC 地址（从设备配置空间读取）
  uint8 mac[6];
  for (int i = 0; i < 6; i++)
    mac[i] = *(volatile uint8 *)(VIRTIO1 + 0x100 + i);
  myprintf("NET: MAC=%02x:%02x:%02x:%02x:%02x:%02x\n",
           (int)mac[0], (int)mac[1], (int)mac[2],
           (int)mac[3], (int)mac[4], (int)mac[5]);
  release_lock(&net_lock);
}

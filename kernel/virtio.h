#ifndef VIRTIO_H
#define VIRTIO_H

#include "types.h"
#include "riscv.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "fs.h"
#include "plic.h"
#include "myprintf.h"
#include "string.h"

struct buf
{
  int32 valid;    // 有效位，数据是否可以直接读取
  int32 disk;     // 磁盘控制位。驱动读写时置为1。处理完后置0
  uint32 dev;     // 设备号
  uint32 blockno; // 块号
  struct sleeplock lock;
  uint32 refcnt;    // 引用计数
  struct buf *prev; // 双向链表，用来维护LRU算法
  struct buf *next;
  uint8 data[BSIZE]; // 数据缓冲区
};

//
// virtio device definitions.
// for both the mmio interface, and virtio descriptors.
// only tested with qemu.
// this is the "legacy" virtio interface.
//
// the virtio spec:
// https://docs.oasis-open.org/virtio/virtio/v1.1/virtio-v1.1.pdf
//

// virtio mmio control registers, mapped starting at 0x10001000.
// from qemu virtio_mmio.h
#define VIRTIO_MMIO_MAGIC_VALUE 0x000 // 0x74726976
#define VIRTIO_MMIO_VERSION 0x004     // version; 1 is legacy
#define VIRTIO_MMIO_DEVICE_ID 0x008   // device type; 1 is net, 2 is disk
#define VIRTIO_MMIO_VENDOR_ID 0x00c   // 0x554d4551
#define VIRTIO_MMIO_DEVICE_FEATURES 0x010
#define VIRTIO_MMIO_DRIVER_FEATURES 0x020
#define VIRTIO_MMIO_GUEST_PAGE_SIZE 0x028  // page size for PFN, write-only
#define VIRTIO_MMIO_QUEUE_SEL 0x030        // select queue, write-only
#define VIRTIO_MMIO_QUEUE_NUM_MAX 0x034    // max size of current queue, read-only
#define VIRTIO_MMIO_QUEUE_NUM 0x038        // size of current queue, write-only
#define VIRTIO_MMIO_QUEUE_ALIGN 0x03c      // used ring alignment, write-only
#define VIRTIO_MMIO_QUEUE_PFN 0x040        // physical page number for queue, read/write
#define VIRTIO_MMIO_QUEUE_READY 0x044      // ready bit
#define VIRTIO_MMIO_QUEUE_NOTIFY 0x050     // write-only
#define VIRTIO_MMIO_INTERRUPT_STATUS 0x060 // read-only
#define VIRTIO_MMIO_INTERRUPT_ACK 0x064    // write-only
#define VIRTIO_MMIO_STATUS 0x070           // read/write

// status register bits, from qemu virtio_config.h
#define VIRTIO_CONFIG_S_ACKNOWLEDGE 1
#define VIRTIO_CONFIG_S_DRIVER 2
#define VIRTIO_CONFIG_S_DRIVER_OK 4
#define VIRTIO_CONFIG_S_FEATURES_OK 8

// device feature bits
#define VIRTIO_BLK_F_RO 5          /* Disk is read-only */
#define VIRTIO_BLK_F_SCSI 7        /* Supports scsi command passthru */
#define VIRTIO_BLK_F_CONFIG_WCE 11 /* Writeback mode available in config */
#define VIRTIO_BLK_F_MQ 12         /* support more than one vq */
#define VIRTIO_F_ANY_LAYOUT 27
#define VIRTIO_RING_F_INDIRECT_DESC 28
#define VIRTIO_RING_F_EVENT_IDX 29

// this many virtio descriptors.
// must be a power of two.
#define NUM 8

// 描述符
struct virtq_desc
{
  uint64 addr;  // 数据的起始地址
  uint32 len;   // 数据长度
  uint16 flags; // 标志位
  uint16 next;  // 下一个索引
};
#define VRING_DESC_F_NEXT 1  // chained with another descriptor
#define VRING_DESC_F_WRITE 2 // device writes (vs read)

// 可用环，防止请求的地方
struct virtq_avail
{
  uint16 flags;     // 标志位，通常为0
  uint16 idx;       // 下一次要放任务的索引
  uint16 ring[NUM]; // 指向描述符表的索引
  uint16 unused;
};

// 已经使用的环元素
struct virtq_used_elem
{
  uint32 id;  // 已经处理完的描述符链表首索引
  uint32 len; // 硬件实际写入的数据长度
};

struct virtq_used
{
  uint16 flags;                     // 标志位，通常为0
  uint16 idx;                       // 硬件没处理一个请求 ，idx+1
  struct virtq_used_elem ring[NUM]; // 存放处理完的元素
};

// these are specific to virtio block devices, e.g. disks,
// described in Section 5.2 of the spec.

#define VIRTIO_BLK_T_IN 0  // read the disk
#define VIRTIO_BLK_T_OUT 1 // write the disk

// virtio块设备协议的请求头
struct virtio_blk_req
{
  uint32 type;     // 操作类型
  uint32 reserved; // 保留字段
  uint64 sector;
};

void virtio_disk_init(void);
void virtio_disk_rw(struct buf *, int);
void virtio_disk_intr(void);

#endif
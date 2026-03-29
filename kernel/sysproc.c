#include"types.h"
#include "spinlock.h"
#include "riscv.h"
#include<stdarg.h>
#include"uart.h"
#include"kmem.h"
#include"vmem.h"
#include"myprintf.h"
#include"trap.h"
#include"proc.h"
#include"virtio.h"





static struct buf test_buf[NPROC];

uint64 sys_testvirtio(void) {
    int pid=myproc()->pid;
    struct buf *b = &test_buf[pid];
    memset(b, 0, sizeof(*b));
    b->blockno = 100+pid;
    char *msg = "hjm";
    memmove(b->data, msg, strlen(msg) + 1);
    myprintf("cpu:%d pid:%d 开始写入\n",r_tp(),pid);
    virtio_disk_rw(b, 1);  
    myprintf("cpu:%d pid:%d 写入完成\n",r_tp(),pid);
    memset(b->data, 0, BSIZE);
    b->disk = 0;
    myprintf("cpu:%d pid:%d 开始读取\n",r_tp(),pid);
    virtio_disk_rw(b, 0); 
    myprintf("cpu:%d pid:%d 读取成功: \"%s\"\n",r_tp(),pid,(char*)b->data);

    while(1){
        yield();
    }
    return 0;
}
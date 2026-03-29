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

extern struct buf* bread(uint32,uint32);
extern void bwrite(struct buf*);
extern void brelse(struct buf*);
extern void bpin(struct buf*);
extern void bunpin(struct buf*);




uint64 sys_testvirtio(void) {
   
    int pid = myproc()->pid;
    uint32 dev = 1;     
    uint32 blockno = 100+pid%3;
    struct buf *b = bread(dev, blockno);
    char msg[21];
    for(int i=0;i<20;i++) msg[i]=pid+'0';
    msg[20]='\0';
    memmove(b->data, msg, strlen(msg) + 1);
    myprintf("cpu:%d pid:%d 开始在 block:%d 中写入: \"%s\"\n", r_tp(), pid, blockno, msg);
    bwrite(b);
    myprintf("cpu:%d pid:%d 写入完成\n", r_tp(), pid);
    brelse(b);
    myprintf("cpu:%d pid:%d 开始读取\n", r_tp(), pid);
    struct buf *bb = bread(dev, blockno);
    myprintf("cpu:%d pid:%d 在 block:%d 中读取成功: \"%s\"\n", r_tp(), pid, blockno, (char*)bb->data);
    brelse(bb);

    while(1){
        yield();
    }
    return 0;
}
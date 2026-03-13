#ifndef RISCV_H
#define RISCV_H

#define PGSIZE 4096

#define PGROUNDUP(sz)  (((sz)+PGSIZE-1) & ~(PGSIZE-1))
#define PGROUNDDOWN(a) ((a) & ~(PGSIZE-1))


#define KERNBASE 0x80000000L
#define PHYSTOP (KERNBASE + 128*1024*1024)

#define PATTERN 0xcc
#include "types.h"

//设置satp寄存器，是否开启页表
static inline void 
w_satp(uint64 x)
{
  asm volatile("csrw satp, %0" : : "r" (x));
}
//返回当前hart id
static inline uint64 r_mhartid(void){
    uint64 x;
    asm volatile("csrr %0, mhartid" : "=r"(x));
    return x;
}

#endif
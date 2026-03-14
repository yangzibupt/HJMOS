#ifndef RISCV_H
#define RISCV_H

#define PGSIZE 4096 // page的大小
#define PGSHIFT 12  // page的偏移位
#define PDSIZE 512 //page directory的大小

#define PGROUNDUP(sz)  (((sz)+PGSIZE-1) & ~(PGSIZE-1)) //按PGSIZE向下取整
#define PGROUNDDOWN(a) ((a) & ~(PGSIZE-1)) //按PGSIZE向下取整


#define KERNBASE 0x80000000L
#define PHYSTOP (KERNBASE + 128*1024*1024)

#define PTE_V      (1L << 0)  // Valid，有效页表项
#define PTE_R      (1L << 1)  // Read，可读
#define PTE_W      (1L << 2)  // Write，可写
#define PTE_X      (1L << 3)  // Execute，可执行
#define PTE_U      (1L << 4)  // User，用户态可访问
#define PTE_G      (1L << 5)  // Global，全局页，不随 ASID 变化失效
#define PTE_A      (1L << 6)  // Accessed，被访问过
#define PTE_D      (1L << 7)  // Dirty，被写过（脏页）

#define PA2PTE(pa) ((((uint64)pa) >> 12) << 10) // PA转PTE
#define PTE2PA(pte) (((pte) >> 10) << 12) //PTE转PA
#define PTE_FLAGS(pte) ((pte) & 0x3FF) //获取pte的标志位
#define PXMASK          0x1FF //PTE索引掩码
#define PXSHIFT(level)  (PGSHIFT+(9*(level))) //PTE需要左移的位数
#define PX(level, va) ((((uint64) (va)) >> PXSHIFT(level)) & PXMASK) //虚拟地址该层的索引

#define PATTERN 0

#define SATP_SV39 (8L << 60)
#define MAKE_SATP(pagetable) (SATP_SV39 | (((uint64)pagetable) >> 12))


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
static inline uint64 r_tp()
{
  uint64 x;
  asm volatile("mv %0, tp" : "=r" (x) );
  return x;
}
static inline void w_tp(uint64 x)
{
  asm volatile("mv tp, %0" : : "r" (x));
}
//清空TLB缓存
static inline void sfence_vma()
{
  asm volatile("sfence.vma zero, zero");
}

static inline uint64 r_satp(void) {
    uint64 x;
    asm volatile("csrr %0, satp" : "=r"(x));
    return x;
}

static inline uint64 r_mstatus(void) {
    uint64 x;
    asm volatile("csrr %0, mstatus" : "=r"(x));
    return x;
}

static inline uint64 r_sstatus(void) {
    uint64 x;
    asm volatile("csrr %0, sstatus" : "=r"(x));
    return x;
}

static inline void w_mstatus(uint64 x)
{
  asm volatile("csrw mstatus, %0" : : "r" (x));
}

static inline void w_mepc(uint64 x)
{
  asm volatile("csrw mepc, %0" : : "r" (x));
}

static inline void w_pmpcfg0(uint64 x)
{
  asm volatile("csrw pmpcfg0, %0" : : "r" (x));
}

static inline void w_pmpaddr0(uint64 x)
{
  asm volatile("csrw pmpaddr0, %0" : : "r" (x));
}


static inline uint64
r_medeleg()
{
  uint64 x;
  asm volatile("csrr %0, medeleg" : "=r" (x) );
  return x;
}

static inline void 
w_medeleg(uint64 x)
{
  asm volatile("csrw medeleg, %0" : : "r" (x));
}

// Machine Interrupt Delegation
static inline uint64
r_mideleg()
{
  uint64 x;
  asm volatile("csrr %0, mideleg" : "=r" (x) );
  return x;
}

static inline void 
w_mideleg(uint64 x)
{
  asm volatile("csrw mideleg, %0" : : "r" (x));
}

#define SIE_SEIE (1L << 9) // external
#define SIE_STIE (1L << 5) // timer
#define SIE_SSIE (1L << 1) // software
static inline uint64
r_sie()
{
  uint64 x;
  asm volatile("csrr %0, sie" : "=r" (x) );
  return x;
}

static inline void 
w_sie(uint64 x)
{
  asm volatile("csrw sie, %0" : : "r" (x));
}
typedef uint64* pagetable_t;
typedef uint64 pte_t;

#endif
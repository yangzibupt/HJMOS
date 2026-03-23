#ifndef PROC_H
#define PROC_H

#include"riscv.h"
#include"vmem.h"
#include"myprintf.h"
#include"spinlock.h"
#include"kmem.h"
#include"trap.h"
// 上下文切换保存的上下文
struct context {
    uint64 ra;
    uint64 sp;

    uint64 s0;
    uint64 s1;
    uint64 s2;
    uint64 s3;
    uint64 s4;
    uint64 s5;
    uint64 s6;
    uint64 s7;
    uint64 s8;
    uint64 s9;
    uint64 s10;
    uint64 s11;
};

// 当前CPU状态
struct cpu {
    struct proc *proc;          // 存储当前cpu正在运行proc，可空
    struct context context;     // 执行swtch()后跳转的上下文
};

extern struct cpu cpus[NCPU];

struct trapframe {
    uint64 kernel_satp;   // pagetable
    uint64 kernel_sp;     // kstack
    uint64 kernel_trap;   // usertrap()
    uint64 epc;           // user的$pc
    uint64 kernel_hartid; 
    uint64 ra;
    uint64 sp;
    uint64 gp;
    uint64 tp;
    uint64 t0;
    uint64 t1;
    uint64 t2;
    uint64 s0;
    uint64 s1;
    uint64 a0;
    uint64 a1;
    uint64 a2;
    uint64 a3;
    uint64 a4;
    uint64 a5;
    uint64 a6;
    uint64 a7;
    uint64 s2;
    uint64 s3;
    uint64 s4;
    uint64 s5;
    uint64 s6;
    uint64 s7;
    uint64 s8;
    uint64 s9;
    uint64 s10;
    uint64 s11;
    uint64 t3;
    uint64 t4;
    uint64 t5;
    uint64 t6;
};

enum procstate { UNUSED, USED, SLEEPING, RUNNABLE, RUNNING, ZOMBIE };


struct proc {
    spinlock_t lock;
    //使用该进程时必须持有lock的字段
    enum procstate state;        // proc状态
    int pid;                     // proc ID
    
    // 不需要持有lock的字段
    uint64 kstack;               // kstack虚拟地址 ，在内核态中使用的栈
    uint64 sz;                   // 记录普通用户已经拥有的空间
    pagetable_t user_pgtbl;       // 用户态中使用的页表
    struct trapframe *trapframe; // trapframe，供用户态trap时使用
    struct context context;      // 上下文
};

struct cpu* mycpu(void);
struct proc* myproc(void);
struct proc* proc_alloc(void);

void init_proc(void);
void init_userproc(void);
void scheduler(void);

void swtch(struct context*, struct context*);
#endif
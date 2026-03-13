/*
init_lock(spinlock_t* lk);      堆lk初始化
acquire_lock(spinlock_t* lk);   获取锁
release_lock(spinlock_t* lk);   释放锁
*/
#ifndef SPIN_H
#define SPIN_H

#include"types.h"
#include"riscv.h"

typedef struct{
    volatile uint32 locked;
}spinlock_t;

void init_lock(spinlock_t* lk);
void acquire_lock(spinlock_t* lk);
void release_lock(spinlock_t* lk);

extern volatile int32 in_panic;
extern spinlock_t panic_lock;

#endif

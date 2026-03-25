#ifndef SLEEPLOCK_H
#define SLEEPLOCK_H

#include"spinlock.h"
#include"scheduler.h"
#include"types.h"

struct sleeplock {
  uint32 locked;        //是否被锁
  spinlock_t spinlock;        //sleeplock的锁
};
void init_sleeplock(struct sleeplock *lk);
void acquire_sleeplock(struct sleeplock *lk);
void release_sleeplock(struct sleeplock *lk);
#endif


#include "spinlock.h"
extern int myprintf(char *fmt,...);
void init_lock(spinlock_t* lk){
    lk->locked=0;
    __sync_synchronize();                              
}

void acquire_lock(spinlock_t* lk){
    myprintf("%d %d\n",lk->locked,&lk->locked);
    while(__sync_lock_test_and_set(&lk->locked,1)!=0){}
    __sync_synchronize();
    
}

void release_lock(spinlock_t* lk){
    __sync_synchronize();
    __sync_lock_release(&lk->locked);
}
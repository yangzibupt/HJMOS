//内核逻辑层入口，目前先测试打印能力
#include"types.h"
#include "spinlock.h"
#include "riscv.h"
#include<stdarg.h>
#include"uart.h"
#include"kmem.h"
#include"vmem.h"
#include"myprintf.h"
#include"trap.h"

extern void test();
volatile int32 inited = 0;
spinlock_t inited_lock;
void main(void){
    if(r_tp()==0){//boot hart需要初始化的
        init_uart();
        init_printf();
        init_kmem();
        init_vmem();
        turn_on_page();
        init_traphartid();
        myprintf("---hart:%d 已启用中断---\n",r_tp());
        __sync_synchronize();
        init_lock(&inited_lock);
        acquire_lock(&inited_lock);
        inited++;
        release_lock(&inited_lock);
    }else{
        while(inited==0){}
        turn_on_page();
        init_traphartid();
        myprintf("---hart:%d 已启用中断---\n",r_tp());
        __sync_synchronize();
        acquire_lock(&inited_lock);
        inited++;
        release_lock(&inited_lock);
    }
    // while(r_tp()==0){
    //     if(inited==NCPU){
    //         myprintf("init over!\n");
    //         break;
    //     } 
    // }

    intr_on();

    test();

    while(1){}
}
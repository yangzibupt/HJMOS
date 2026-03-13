//内核逻辑层入口，目前先测试打印能力
#include"types.h"
#include "spinlock.h"
#include "riscv.h"
#include<stdarg.h>
#include"uart.h"
#include"kmem.h"

extern void test();
volatile int32 inited = 0;

void main(void){
    
    if(r_mhartid()==0){
        init_uart();
        sys_uart_puts("uart初始化完成---\n");
        init_kmem();
        sys_uart_puts("kmem初始化完成---\n");
        init_lock(&panic_lock);
        __sync_synchronize();
        inited=1;
    }else{
        while(inited==0){
            __sync_synchronize();
            if(in_panic == 1){
                while(1){}
            }
        }
        init_lock(&panic_lock);
        __sync_synchronize();

    }
    while(1){
        __sync_synchronize();
        if(in_panic == 1){
            while(1){}
        }
        test();
    }
    
}

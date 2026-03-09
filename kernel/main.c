//内核逻辑层入口，目前先测试打印能力
#include"types.h"
#include "spinlock.h"
#include "riscv.h"
#include<stdarg.h>
#include"uart.h"


extern int myprintf(char *fmt,...);
volatile int32 inited = 0;

void main(void){
    
    if(r_mhartid()==0){//boot hart需要初始化的
        init_uart();
        __sync_synchronize();
        sys_uart_putc('1');
        inited=1;
    }else{
        while(inited==0){}
        __sync_synchronize();

    }
    while(1){}
}
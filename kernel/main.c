//内核逻辑层入口，目前先测试打印能力
#include"types.h"
#include "spinlock.h"
#include "riscv.h"
#include<stdarg.h>
#include"uart.h"
#include"kmem.h"
#include"vmem.h"
#include"myprintf.h"

extern void test();
volatile int32 inited = 0;

void main(void){
    init_uart();
    sys_uart_puts("---enter main    ---\n");
    if(r_mhartid()==0){//boot hart需要初始化的
        init_uart();
        sys_uart_puts("---uart串口初始化完成    ---\n");
        init_kmem();
        sys_uart_puts("---分页初始化完成        ---\n");
        init_vmem();
        sys_uart_puts("---页表初始化完成        ---\n");
        turn_on_page();
        myprintf("hart:%d 已启用页表映射\n",r_mhartid());
        test();
        __sync_synchronize();
        inited=1;
    }else{
        while(inited==0){}
        turn_on_page();
        // myprintf("hart:%d 已启用页表映射\n",r_mhartid());
        __sync_synchronize();

    }
    // myprintf("hart:%d 启动完毕\n",r_mhartid());
    while(1){}
    
}
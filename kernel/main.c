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
    if(r_tp()==0){//boot hart需要初始化的
        init_uart();
        sys_uart_puts("---uart串口初始化完成    ---\n");
        init_kmem();
        sys_uart_puts("---分页初始化完成        ---\n");
        init_vmem();
        sys_uart_puts("---页表初始化完成        ---\n");
        uint64 va=0x8000002e;
        myprintf("va:%p pte:%p pa:%p\n",va,(uint64)*walk(kl_pgtbl,va),(uint64)PTE2PA(*walk(kl_pgtbl,va))+(va&0xfff));
        turn_on_page();
        myprintf("hart:%d 已启用页表映射\n",r_tp());
        test();
        sys_uart_putc('B');
        __sync_synchronize();
        inited=1;
    }else{
        while(inited==0){}
        turn_on_page();
        __sync_synchronize();

    }
    while(1){}
    
}
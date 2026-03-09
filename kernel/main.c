//内核逻辑层入口，目前先测试打印能力
#include"types.h"
#include "spinlock.h"
#include "riscv.h"
#include<stdarg.h>


#define UART0 0x10000000L //QEMU virt中负责字符串输出的uart基地址
extern int myprintf(char *fmt,...);
spinlock_t lk;//lk是全局锁
volatile int32 inited = 0;

void main(void){
    if(r_mhartid()==0){//只有第一个hart需要init锁
        init_lock(&lk);
        __sync_synchronize();
        inited=1;
    }else{
        while(inited==0){}
        __sync_synchronize();
    }
    
    acquire_lock(&lk);
    myprintf("hello! from hartid from%d\n",r_mhartid());//调试用
    release_lock(&lk);
    while(1){}
}
//内核逻辑层入口，目前先测试打印能力
#include"types.h"
#include "spinlock.h"
#define UART0 0x10000000L //QEMU virt中负责字符串输出的uart基地址

static void putc(char c){//尽量用static定义这种非递归函数
    *(volatile uint8*)UART0 = c;//volatile 告诉编译器编译为真实地址，不能优化
}
static void puts(const char *s){
    while(*s) putc(*s++);
}
void main(void){
    spinlock_t lk;
    init_lock(&lk);
    acquire_lock(&lk);
    puts("hello world!\n你好世界\n");
    release_lock(&lk);
    while(1){}
}
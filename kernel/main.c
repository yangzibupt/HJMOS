//内核逻辑层入口，目前先测试打印能力
#include"types.h"
#include "spinlock.h"
#define UART0 0x10000000L //QEMU virt中负责字符串输出的uart基地址
static inline uint64 r_mhartid(void){
    uint64 x;
    asm volatile("csrr %0, mhartid" : "=r"(x));
    return x;
}
spinlock_t lk;
static volatile int lock_inited = 0;
static void putc(char c){//尽量用static定义这种非递归函数
    *(volatile uint8*)UART0 = c;//volatile 告诉编译器编译为真实地址，不能优化
}
static void puts(const char *s){
    while(*s) putc(*s++);
}
void main(void){
    
    if(r_mhartid() == 0){
        init_lock(&lk);                 // 只初始化一次
        __sync_synchronize();                  // 内存屏障
        lock_inited = 1;                       // 发布初始化完成
    } else {
        while(lock_inited == 0) ;              // 等待 hart0 完成初始化
        __sync_synchronize();                  // 看到完成标志后再继续
    }
    acquire_lock(&lk);
    puts("hello world!\n你好世界\n");
    release_lock(&lk);
    while(1){}
}

#include<stdint.h>

#define UART0 0x10000000L //QEMU virt中负责字符串输出的uart基地址

// 新增：声明printf_test函数（来自printf.c）
extern void printf_test();

static void putc(char c){//尽量用static定义这种非递归函数
    *(volatile uint8_t*)UART0 = c;//volatile 告诉编译器编译为真实地址，不能优化
}
static void puts(const char *s){
    while(*s) putc(*s++);
}
void main(void){
    // 新增：调用printf测试函数（优先测试自定义printf）
    printf_test();
    
    // 保留原有测试逻辑
    puts("hello world!\n你好世界\n");
    while(1){}
}
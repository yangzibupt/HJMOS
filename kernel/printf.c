#include<stdint.h>

#define UART0 0x10000000L // 和main.c保持一致的UART基地址

// 底层字符输出（复用你的putc逻辑）
static void putc(char c){
    *(volatile uint8_t*)UART0 = c;
}

// 字符串输出（复用你的puts逻辑）
static void puts(const char *s){
    while(*s) putc(*s++);
}

// 实现printf函数（基础版：仅支持字符串输出）
void printf(const char *fmt, ...) {
    puts(fmt); // 直接调用puts输出字符串
}

// 测试函数：供main.c调用
void printf_test() {
    printf("=== printf test (yangzi-branch) ===\n");
    printf("Hello xv6! This is my printf function.\n");
    printf("你好，世界！\n");
}
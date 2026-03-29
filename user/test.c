#include "kernel/myprintf.h"
#include "kernel/types.h"
#define UART0 0x10000000L // QEMU virt中负责字符串输出的uart基地址

static void putc(char c)
{
    *(volatile unsigned char *)UART0 = c;
}
static void puts(const char *s)
{
    while (*s)
        putc(*s++);
}
int main()
{
    puts("123abc");
    while (1)
    {
    }
}
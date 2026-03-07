#include<stdint.h>
#include<stdarg.h>

#define UART0 0x10000000L

static void putc(char c){
    *(volatile uint8_t*)UART0 = c;
}

static void puts(const char *s){
    while(*s) putc(*s++);
}

static void print_num(unsigned long num, int base){
    char digits[] = "0123456789abcdef";
    char buf[64];
    int i = 0;
    
    if(num == 0){
        putc('0');
        return;
    }
    
    while(num > 0){
        buf[i++] = digits[num % base];
        num /= base;
    }
    
    while(i > 0){
        putc(buf[--i]);
    }
}

int printf(const char *fmt, ...){
    va_list args;
    va_start(args, fmt);
    
    while(*fmt){
        if(*fmt == '%'){
            fmt++;
            switch(*fmt){
                case 's':{
                    char *s = va_arg(args, char *);
                    puts(s);
                    break;
                }
                case 'd':{
                    int num = va_arg(args, int);
                    if(num < 0){
                        putc('-');
                        num = -num;
                    }
                    print_num((unsigned long)num, 10);
                    break;
                }
                case 'x':{
                    unsigned long num = va_arg(args, unsigned long);
                    print_num(num, 16);
                    break;
                }
                case 'c':{
                    int c = va_arg(args, int);
                    putc((char)c);
                    break;
                }
                case '%':{
                    putc('%');
                    break;
                }
            }
        }else{
            putc(*fmt);
        }
        fmt++;
    }
    
    va_end(args);
    return 0;
}

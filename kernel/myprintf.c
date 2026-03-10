#include <stdarg.h>
#include <stdint.h>
#include "uart.h"
#include "types.h"

static void myput(char c, char **pp) {
    **pp = c;
    (*pp)++;
}

static void printint(int d, char **pp, const char * const end) {
    if (d < 0 && *pp<end) {//这里加的检测好像有点多余
        myput('-', pp);
        // 简化处理，先不处理 INT_MIN 极端值
        d = -d;
    }
    if (d / 10) {
        printint(d / 10, pp, end);
    }
    if(*pp<end) //添加检测：不允许超过边界
        myput((char)('0' + (d % 10)), pp);
}

static void printchars(const char *s, char **pp, const char * const end) {
    if (s == 0) s = "(null)";
    while (*s && *pp<end ) {
        myput(*s++, pp);
    }
}

// 支持 %d, %s, %c, %%
int myprintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    char buffer[1024];
    char *p = buffer;
    char *end = buffer + sizeof(buffer) - 1; 

    for (int i = 0; fmt[i] != '\0' && p < end; i++) {
        if (fmt[i] != '%') {
            myput(fmt[i], &p);
            continue;
        }

        i++;
        if (fmt[i] == '\0') {
            if (p < end) myput('%', &p);
            break;
        }

        switch (fmt[i]) {
            case 'd': {
                int d = va_arg(args, int);
                printint(d, &p, end);
                break;
            }
            case 's': {
                const char *s = va_arg(args, const char *);
                printchars(s, &p,end);
                break;
            }
            case 'c': {
                int c = va_arg(args, int);
                myput((char)c, &p);
                break;
            }
            case '%': {
                myput('%', &p);
                break;
            }
            default: {
                myput('%', &p);
                if (p < end) myput(fmt[i], &p);
                break;
            }
        }
    }

    *p = '\0';      
    uart_puts(buffer);

    va_end(args);
    return 0;
}
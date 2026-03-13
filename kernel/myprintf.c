#include"myprintf.h"

static void myput(char c, char **pp, char *end) {
    if (*pp < end) {
        **pp = c;
        (*pp)++;
    }
}

static void print_dec(int d, char **pp, char *end) {
    char buf[32];
    int i = 0;
    unsigned int x;

    if (d < 0) {
        myput('-', pp, end);
        x = (unsigned int)(-d);
    } else {
        x = (unsigned int)d;
    }

    if (x == 0) {
        myput('0', pp, end);
        return;
    }

    while (x > 0 && i < (int)sizeof(buf)) {
        buf[i++] = '0' + (x % 10);
        x /= 10;
    }

    while (i > 0) {
        myput(buf[--i], pp, end);
    }
}

static void print_udec(unsigned int x, char **pp, char *end) {
    char buf[32];
    int i = 0;

    if (x == 0) {
        myput('0', pp, end);
        return;
    }

    while (x > 0 && i < (int)sizeof(buf)) {
        buf[i++] = '0' + (x % 10);
        x /= 10;
    }

    while (i > 0) {
        myput(buf[--i], pp, end);
    }
}

static void print_hex(unsigned long x, char **pp, char *end) {
    char buf[32];
    int i = 0;
    const char *digits = "0123456789abcdef";

    if (x == 0) {
        myput('0', pp, end);
        return;
    }

    while (x > 0 && i < (int)sizeof(buf)) {
        buf[i++] = digits[x & 0xf];
        x >>= 4;
    }

    while (i > 0) {
        myput(buf[--i], pp, end);
    }
}

static void print_ptr(void *pval, char **pp, char *end) {
    unsigned long x = (unsigned long)pval;
    const char *digits = "0123456789abcdef";
    int i;
    char buf[2 + sizeof(unsigned long) * 2];

    myput('0', pp, end);
    myput('x', pp, end);

    for (i = (int)(sizeof(unsigned long) * 2) - 1; i >= 0; i--) {
        buf[i] = digits[x & 0xf];
        x >>= 4;
    }
    for (i = 0; i < (int)(sizeof(unsigned long) * 2); i++) {
        myput(buf[i], pp, end);
    }
}

static void print_str(const char *s, char **pp, char *end) {
    if (s == 0)
        s = "(null)";
    while (*s) {
        myput(*s++, pp, end);
    }
}


int myprintf(const char *fmt, ...) {
    if(in_panic == 1){
        return 0;
    }
    va_list args;
    va_start(args, fmt);

    char buf[256];
    char *p = buf;
    char *end = buf + sizeof(buf) - 1;

    for (int i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] != '%') {
            myput(fmt[i], &p, end);
            continue;
        }

        i++;
        char c = fmt[i];
        if (c == '\0') {
            myput('%', &p, end);
            break;
        }

        switch (c) {
        case 'd': {
            int d = va_arg(args, int);
            print_dec(d, &p, end);
            break;
        }
        case 'u': {
            unsigned int u = va_arg(args, unsigned int);
            print_udec(u, &p, end);
            break;
        }
        case 'x': {
            unsigned int x = va_arg(args, unsigned int);
            print_hex((unsigned long)x, &p, end);
            break;
        }
        case 'p': {
            void *ptr = va_arg(args, void *);
            print_ptr(ptr, &p, end);
            break;
        }
        case 's': {
            const char *s = va_arg(args, const char *);
            print_str(s, &p, end);
            break;
        }
        case 'c': {
            int ch = va_arg(args, int);
            myput((char)ch, &p, end);
            break;
        }
        case '%': {
            myput('%', &p, end);
            break;
        }
        default:
            myput('%', &p, end);
            myput(c, &p, end);
            break;
        }
    }

    *p = '\0';

    uart_puts(buf);

    va_end(args);
    return 0;
}

void panic(const char *msg){
    while(__sync_lock_test_and_set(&panic_lock.locked, 1) != 0){}
    __sync_synchronize();
    if(in_panic == 1){
        while(1){}
    }
    in_panic = 1;
    __sync_synchronize();
    acquire_lock(&uart_lock);
    sys_uart_puts((int8*)"panic: ");
    sys_uart_puts((int8*)msg);
    sys_uart_puts((int8*)"\n");
    release_lock(&uart_lock);
    while(1){}
}

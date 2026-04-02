#ifndef USERIO_H
#define USERIO_H

#include "userlib.h"

#define UART_PUTC 0
#define UART_PUTS 1
#define UART_GETC 2
#define UART_GETC_BLOCKING 3
#define UART_GETS_BLOCKING 4

#define BUFFER ((1L << (9 + 9 + 9 + 12 - 1)) - 3 * 4096)

typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#define va_end(ap) __builtin_va_end(ap)

/* ========== 基础系统调用封装 ========== */

static inline void uart_putc(char c)
{
    uart(UART_PUTC, (long)c);
}

static inline void uart_puts(const char *s)
{
    uart(UART_PUTS, (long)s);
}

static inline char uart_getc(void)
{
    return (char)uart(UART_GETC, 0);
}

static inline char uart_getc_blocking(void)
{
    return (char)uart(UART_GETC_BLOCKING, 0);
}

static inline int uart_gets_blocking(void)
{
    return uart(UART_GETS_BLOCKING, 0);
}

/* ========== putchar / getchar（必须在 printf/scanf 之前）========== */

static inline int putchar(int c)
{
    uart_putc((char)c);
    return c;
}

static inline int getchar(void)
{
    return (int)uart_getc_blocking();
}

/* ========== 辅助函数 ========== */

static inline int _strlen(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}

static int _utoa(char *buf, int bufsz, unsigned long val, int base, int uppercase)
{
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    int pos = bufsz - 1;
    buf[pos] = '\0';
    if (val == 0)
    {
        buf[--pos] = '0';
        return pos;
    }
    while (val && pos > 0)
    {
        buf[--pos] = digits[val % base];
        val /= base;
    }
    return pos;
}

static int _itoa(char *buf, int bufsz, long val)
{
    int neg = 0;
    unsigned long uval;
    if (val < 0)
    {
        neg = 1;
        uval = (unsigned long)(-val);
    }
    else
    {
        uval = (unsigned long)val;
    }
    int pos = _utoa(buf, bufsz, uval, 10, 0);
    if (neg)
        buf[--pos] = '-';
    return pos;
}

/* ========== printf ========== */

__attribute__((unused)) static int printf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);

    int written = 0;
    char numbuf[32];

    for (int i = 0; fmt[i]; i++)
    {
        if (fmt[i] != '%')
        {
            putchar(fmt[i]);
            written++;
            continue;
        }

        i++;
        if (!fmt[i])
            break;

        switch (fmt[i])
        {
        case 'd':
        {
            long val = (long)va_arg(ap, int);
            int pos = _itoa(numbuf, sizeof(numbuf), val);
            uart_puts(&numbuf[pos]);
            written += _strlen(&numbuf[pos]);
            break;
        }
        case 'l':
        {
            if (fmt[i + 1] == 'd')
            {
                i++;
                long val = va_arg(ap, long);
                int pos = _itoa(numbuf, sizeof(numbuf), val);
                uart_puts(&numbuf[pos]);
                written += _strlen(&numbuf[pos]);
            }
            break;
        }
        case 'u':
        {
            unsigned int val = va_arg(ap, unsigned int);
            int pos = _utoa(numbuf, sizeof(numbuf), val, 10, 0);
            uart_puts(&numbuf[pos]);
            written += _strlen(&numbuf[pos]);
            break;
        }
        case 'x':
        {
            unsigned long val = va_arg(ap, unsigned long);
            int pos = _utoa(numbuf, sizeof(numbuf), val, 16, 0);
            uart_puts(&numbuf[pos]);
            written += _strlen(&numbuf[pos]);
            break;
        }
        case 'X':
        {
            unsigned long val = va_arg(ap, unsigned long);
            int pos = _utoa(numbuf, sizeof(numbuf), val, 16, 1);
            uart_puts(&numbuf[pos]);
            written += _strlen(&numbuf[pos]);
            break;
        }
        case 'p':
        {
            void *ptr = va_arg(ap, void *);
            uart_puts("0x");
            written += 2;
            int pos = _utoa(numbuf, sizeof(numbuf), (unsigned long)ptr, 16, 0);
            uart_puts(&numbuf[pos]);
            written += _strlen(&numbuf[pos]);
            break;
        }
        case 's':
        {
            const char *s = va_arg(ap, const char *);
            if (!s)
                s = "(null)";
            uart_puts(s);
            written += _strlen(s);
            break;
        }
        case 'c':
        {
            char c = (char)va_arg(ap, int);
            putchar(c);
            written++;
            break;
        }
        case '%':
        {
            putchar('%');
            written++;
            break;
        }
        default:
        {
            putchar('%');
            putchar(fmt[i]);
            written += 2;
            break;
        }
        }
    }

    va_end(ap);
    return written;
}

/* ========== 辅助 ========== */

static inline int _isspace(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static inline int _isdigit(int c)
{
    return c >= '0' && c <= '9';
}

/* ========== scanf（行缓冲版本）========== */

__attribute__((unused)) static int scanf(const char *fmt, ...)
{
    int sz = uart_gets_blocking();
    if (sz <= 0)
        return 0;

    char line[512];
    for (int i = 0; i < sz && i < 511; i++)
        line[i] = ((char *)BUFFER)[i];
    line[sz < 511 ? sz : 511] = '\0';

    va_list ap;
    va_start(ap, fmt);

    int matched = 0;
    int pos = 0;

    for (int i = 0; fmt[i]; i++)
    {
        if (_isspace(fmt[i]))
        {
            while (pos < sz && _isspace(line[pos]))
                pos++;
            continue;
        }
        if (fmt[i] != '%')
        {
            if (pos >= sz || line[pos] != fmt[i])
                goto end;
            pos++;
            continue;
        }

        i++;
        if (!fmt[i])
            break;

        switch (fmt[i])
        {
        case 'd':
        {
            int *out = va_arg(ap, int *);
            while (pos < sz && _isspace(line[pos]))
                pos++;

            int neg = 0;
            if (pos < sz && line[pos] == '-')
            {
                neg = 1;
                pos++;
            }
            else if (pos < sz && line[pos] == '+')
            {
                pos++;
            }

            if (pos >= sz || !_isdigit(line[pos]))
                goto end;

            int val = 0;
            while (pos < sz && _isdigit(line[pos]))
            {
                val = val * 10 + (line[pos] - '0');
                pos++;
            }
            *out = neg ? -val : val;
            matched++;
            break;
        }
        case 's':
        {
            char *out = va_arg(ap, char *);
            while (pos < sz && _isspace(line[pos]))
                pos++;
            int j = 0;
            while (pos < sz && !_isspace(line[pos]))
            {
                out[j++] = line[pos++];
            }
            out[j] = '\0';
            if (j > 0)
                matched++;
            else
                goto end;
            break;
        }
        case 'c':
        {
            char *out = va_arg(ap, char *);
            if (pos >= sz)
                goto end;
            *out = line[pos++];
            matched++;
            break;
        }
        default:
            goto end;
        }
    }

end:
    va_end(ap);
    return matched;
}

#endif /* USERIO_H */
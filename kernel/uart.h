#ifndef UART_H
#define UART_H

#include"types.h"
#include"spinlock.h"

#define UART0 0x10000000L

#define UART_REG(reg) ((volatile int8 *)(UART0 + reg))

#define RHR 0
#define THR 0
#define DLL 0
#define IER 1
#define DLM 1
#define FCR 2
#define ISR 2
#define LCR 3
#define MCR 4
#define LSR 5
#define MSR 6
#define SPR 7

#define LSR_RX_READY (1 << 0)
#define LSR_TX_IDLE  (1 << 5)

#define UART_BUF_SIZE 256

typedef struct {
    uint8 buffer[UART_BUF_SIZE];
    volatile uint32 head;
    volatile uint32 tail;
    spinlock_t lock;
} uart_ringbuf_t;

#define uart_read_reg(reg) (*(UART_REG(reg)))
#define uart_write_reg(reg, v) (*(UART_REG(reg)) = (v))

extern spinlock_t uart_lock;

void init_uart();
void uart_init_buf(void);
void uart_fill_buf(void);
int uart_kbhit(void);
int uart_getchar(void);

void sys_uart_putc(int8 c);
void sys_uart_puts(int8* s);
void uart_puts(int8* s);
#endif

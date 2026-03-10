#include"uart.h"

static spinlock_t uart_lock;
static uart_ringbuf_t uart_buf;

void init_uart(){
    uart_write_reg(IER, 0x00);
    int8 lcr = uart_read_reg(LCR);
	uart_write_reg(LCR, lcr | (1 << 7));
	uart_write_reg(DLL, 0x03);
	uart_write_reg(DLM, 0x00);
    lcr = 0;
	uart_write_reg(LCR, lcr | 3);
    init_lock(&uart_lock);
    uart_init_buf();
}

void uart_init_buf(void){
    init_lock(&uart_buf.lock);
    uart_buf.head = 0;
    uart_buf.tail = 0;
}

void uart_fill_buf(void){
    while ((uart_read_reg(LSR) & LSR_RX_READY) != 0){
        uint8 c = uart_read_reg(RHR);
        uint32 next_tail = (uart_buf.tail + 1) % UART_BUF_SIZE;
        if (next_tail != uart_buf.head){
            uart_buf.buffer[uart_buf.tail] = c;
            uart_buf.tail = next_tail;
        }
    }
}

int uart_kbhit(void){
    return uart_buf.head != uart_buf.tail;
}

int uart_getchar(void){
    while (uart_buf.head == uart_buf.tail){
        uart_fill_buf();
    }
    uint8 c = uart_buf.buffer[uart_buf.head];
    uart_buf.head = (uart_buf.head + 1) % UART_BUF_SIZE;
    return c;
}

void sys_uart_putc(int8 c){
    while ((uart_read_reg(LSR) & LSR_TX_IDLE) == 0){}
	uart_write_reg(THR, c);
}
void sys_uart_puts(int8* s){
    while(*s){
        sys_uart_putc(*s++);
    }
}
void uart_puts(int8* s){
    acquire_lock(&uart_lock);
    while(*s){
        sys_uart_putc(*s++);
    }
    release_lock(&uart_lock);
}

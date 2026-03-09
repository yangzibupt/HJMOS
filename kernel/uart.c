#include"uart.h"

static spinlock_t uart_lock;
void init_uart(){
    //关闭中断
    uart_write_reg(IER, 0x00);  
    //设置波特率
    uint8 lcr = uart_read_reg(LCR);
	uart_write_reg(LCR, lcr | (1 << 7));
	uart_write_reg(DLL, 0x03);
	uart_write_reg(DLM, 0x00);
    /*
     * 继续设置异步数据通信格式：
     * - 字长（每个数据字的位数）：8 位
     * - 停止位数量：当字长为 8 位时，使用 1 位停止位
     * - 无校验位
     * - 不启用中断信号（break control）
     * - 禁用波特率锁存器（baud latch）
     */
    lcr = 0;
	uart_write_reg(LCR, lcr | 3);
    init_lock(uart_lock);
}

void sys_uart_putc(uint8 c){
    while ((uart_read_reg(LSR) & LSR_TX_IDLE) == 0){}
	uart_write_reg(THR, c);
}
void sys_uart_puts(uint8* s){
    while(*s){
        sys_uart_putc(*s++);
    }
}
void uart_puts(uint8* s){
    acquire_lock(uart_lock);
    while(*s){
        sys_uart_putc(*s++);
    }
    release_lock(uart_lock);
}

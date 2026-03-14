#include"uart.h"

static spinlock_t uart_lock;
void init_uart(){
    //关闭中断
    uart_write_reg(IER, 0x00);  
    //设置波特率
    int8 lcr = uart_read_reg(LCR);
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
    init_lock(&uart_lock);
}

//输出字符，无自旋锁
void sys_uart_putc(int8 c){
    while ((uart_read_reg(LSR) & LSR_TX_IDLE) == 0){}
	uart_write_reg(THR, c);
}

//输出字符串，无自旋锁
void sys_uart_puts(int8* s){
    while(*s){
        sys_uart_putc(*s++);
    }
}

//输出字符
void uart_puts(int8* s){
    acquire_lock(&uart_lock);
    while(*s){
        sys_uart_putc(*s++);
    }
    release_lock(&uart_lock);
}

void debug_uart_va(pagetable_t pt) {
    uint64 va = UART0;  // 你在 C 里用来访问 UART 的那个宏
    pte_t *pte = find_pte(pt, va);
    if (!pte) {
        myprintf("no PTE for va=0x%lx (UART0 macro)\n", va);
    } else {
        myprintf("UART0 macro va=0x%lx -> pte=0x%lx pa=0x%lx\n",
                 va, *pte, PTE2PA(*pte));
    }
}

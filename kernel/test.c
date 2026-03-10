#include"riscv.h"
#include"uart.h"

extern int myprintf(char *fmt,...);
void test(){
    myprintf("hart: %d\n",r_mhartid());
    myprintf("kl 缓冲区，环形256：\n");
    while(1){
        uart_fill_buf();
        int count = 0;
        while(uart_kbhit() && count < 100){
            int c = uart_getchar();
            myprintf("%c", c);
            count++;
        }
    }
}
///mnt/e/hjmos/hjmos-master/hjmos-master
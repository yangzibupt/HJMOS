#include"riscv.h"

extern int myprintf(char *fmt,...);
void test(){
    myprintf("hart: %d\n",r_mhartid());
}
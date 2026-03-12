#include"riscv.h"

extern int myprintf(char *fmt,...);
//在这里测试
void test(){
    myprintf("hart: %d\n",r_mhartid());
}
/*
用于汇编入口和内核逻辑之间的过渡层
后续添加：关中断，设置trap向量，初始化页表
*/
#include"riscv.h"

extern void main(void);

void start(void){
    w_satp(0);
    main();
    while(1){}
}
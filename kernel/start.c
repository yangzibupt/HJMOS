/*
用于汇编入口和内核逻辑之间的过渡层
后续添加：关中断，设置trap向量，初始化页表
*/
#include"riscv.h"

extern void main(void);

void start(void){
    w_satp(0);
    uint64 mstatus = r_mstatus();
    mstatus &= ~((uint64)3 << 11);   // 清 MPP
    mstatus |=  (uint64)1 << 11;     // MPP = S (01)
    w_mstatus(mstatus);

    w_medeleg(0xffff);
    w_mideleg(0xffff);
    w_sie(r_sie() | SIE_SEIE | SIE_STIE | SIE_SSIE);
    // 设置 mepc 为 main 的地址
    w_mepc((uint64)main);
    w_pmpaddr0(0x3fffffffffffffull);
    w_pmpcfg0(0xf);

    int id = r_mhartid();
    w_tp(id);
    // 切换到 S 模式

    asm volatile("mret");
    while(1){}
}
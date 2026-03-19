#include"trap.h"

extern void kernelvec();



void init_traphartid(void){ 
    w_stvec((uint64)kernelvec);
    w_sie(r_sie() | SIE_SSIE);
}

void kerneltrap(){
    uint64 scause = r_scause();
    // uint64 sepc = r_sepc();
    // uint64 stval = r_stval();
    if(scause == 0x8000000000000001L) {
        // 清除 SSIP，否则会反复触发
        w_sip(r_sip() & ~SIP_SSIP);
        // myprintf("timer interrupt: hartid=%d\n", r_tp());
    }
}

void usertrapret(void)
{
    myprintf("get in usertrapret");
    while(1){}
}

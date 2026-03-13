#include"riscv.h"
#include"myprintf.h"

void test(){
    if(in_panic == 1){
        __sync_synchronize();
        while(1){}
    }
    if(in_panic == 1){
        __sync_synchronize();
        while(1){}
    }
    myprintf("hart: %d\n",r_mhartid());
    if(in_panic == 1){
        __sync_synchronize();
        while(1){}
    }
    panic("孔令panic。。。。吗？");
}

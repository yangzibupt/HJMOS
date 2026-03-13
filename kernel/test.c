#include"riscv.h"
#include"myprintf.h"

void test(){
    if(in_panic == 1){
        while(1){}
    }
    myprintf("hart: %d\n",r_mhartid());
    panic("孔令panic。。。。吗？");
}

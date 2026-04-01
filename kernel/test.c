
#include "myprintf.h"


void test() {
    asm volatile(
        "li a7, 22\n"
        "ecall\n"
        :           
        :           
        : "a7"      
    );
}
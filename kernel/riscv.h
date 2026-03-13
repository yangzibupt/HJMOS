#ifndef RISCV_H
#define RISCV_H

#include "types.h"
static inline uint64 r_mhartid(void){
    uint64 x;
    asm volatile("csrr %0, mhartid" : "=r"(x));
    return x;
}

#endif
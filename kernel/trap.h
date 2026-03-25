#ifndef TRAP_H
#define TRAP_H
#include"riscv.h"
#include"myprintf.h"
#include"scheduler.h"
#include"types.h"
void init_traphartid(void);
void usertrapret(void);
#endif
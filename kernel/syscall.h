#ifndef SYSCALL_H
#define SYSCALL_H

#include "types.h"
#include "proc.h"
#include "myprintf.h"

#define SYS_testvirtio 22

void syscall(void);

#endif
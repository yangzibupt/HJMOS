#ifndef EXE_H
#define EXE_H

#include "types.h"
#include "myprintf.h"
#include "string.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "elf.h"
#include "flash.h"

void free_user_pagetable(pagetable_t pagetable);
int exec(char *name, char **argv);
#endif
#ifndef UVMEM_H
#define UVMEM_H

#include "types.h"
#include "riscv.h"
#include "spinlock.h"
#include "myprintf.h"
#include "string.h"
#include "kmem.h"
#include "proc.h"
#include "vmem.h"

void uvminit(pagetable_t pagetable, uint8 *src, uint32 sz);

#endif
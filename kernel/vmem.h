#ifndef VMEM_H
#define VMEM_H

#include "types.h"
#include "riscv.h"
#include "spinlock.h"
#include "myprintf.h"
#include "string.h"
#include "kmem.h"
#include "proc.h"
#include "plic.h"

extern pagetable_t kl_pgtbl;

void init_vmem(void);
void turn_on_page(void);
int init_pte(pagetable_t pagetable, uint64 va, uint64 pa, int32 perm);
int init_range_pte(pagetable_t pagetable, uint64 va, uint64 pa, uint64 size, int perm);
void free_pgtbl_pte(pagetable_t pagetable);
void unmap_leaf_pte(pagetable_t pagetable);
// debug
pte_t *find_pte(pagetable_t pagetable, uint64 va);
#endif
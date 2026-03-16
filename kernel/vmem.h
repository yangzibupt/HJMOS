#ifndef VMEM_H
#define VMEM_H

#include"types.h"
#include"riscv.h"
#include"spinlock.h"
#include"myprintf.h"
#include"string.h"
#include"kmem.h"


extern pagetable_t kl_pgtbl; 

void init_vmem(void);
void turn_on_page(void);
int init_pte(pagetable_t pagetable,uint64 va,uint64 pa,int32 perm);
void init_range_pte(pagetable_t pagetable,uint64 va,uint64 pa,uint64 size,int perm);

//debug
pte_t* find_pte(pagetable_t pagetable,uint64 va);
uint64 va_from_pa(pagetable_t pagetable, uint64 pa);
#endif
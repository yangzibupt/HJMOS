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
#include "flash.h"

extern pagetable_t kl_pgtbl;

void init_vmem(void);
void turn_on_page(void);
int init_pte(pagetable_t pagetable, uint64 va, uint64 pa, int32 perm);
int init_range_pte(pagetable_t pagetable, uint64 va, uint64 pa, uint64 size, int perm);
void free_pgtbl_pte(pagetable_t pagetable);
void unmap_leaf_pte(pagetable_t pagetable);
void uvminit(pagetable_t pagetable, uint8 *src, uint32 sz);
uint64 walkaddr(pagetable_t pagetable, uint64 va);
uint64 uvmalloc(pagetable_t pagetable, uint64 oldsz, uint64 newsz, int perm);
void uvmclear(pagetable_t pagetable, uint64 va);
int copyin(pagetable_t pagetable, char *dst, uint64 srcva, uint64 len);
int copyout(pagetable_t pagetable, uint64 dstva, char *src, uint64 len);
int copyinstr(pagetable_t pagetable, char *dst, uint64 srcva, uint64 max);
// debug
pte_t *find_pte(pagetable_t pagetable, uint64 va);
#endif
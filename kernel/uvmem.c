#include "uvmem.h"

// 用户栈内存初始化
void uvminit(pagetable_t pagetable, uint8 *src, uint32 sz)
{
    if (sz > PGSIZE)
        panic("uvminit: large src");
    void *mem = kmem_alloc();
    memset(mem, 0, PGSIZE);
    init_pte(pagetable, 0, (uint64)mem, PTE_W | PTE_R | PTE_X | PTE_U);
    memmove(mem, src, sz);
}
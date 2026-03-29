#include "vmem.h"

extern char ETEXT[];
extern char trampoline[];
pagetable_t kl_pgtbl;

// 初始化虚拟地址配置
void init_vmem(void)
{
    kl_pgtbl = (pagetable_t)kmem_alloc();
    if (kl_pgtbl == 0)
    {
        myprintf("alloc kernel page failed\n");
        while (1)
        {
        }
    }
    init_range_pte(kl_pgtbl, UART0, UART0, PGSIZE, PTE_W | PTE_R);
    init_range_pte(kl_pgtbl, PLIC, PLIC, 0x400000, PTE_R | PTE_W);
    init_range_pte(kl_pgtbl, VIRTIO0, VIRTIO0, PGSIZE, PTE_R | PTE_W);
    init_range_pte(kl_pgtbl, KERNBASE, KERNBASE, (uint64)ETEXT - KERNBASE, PTE_X | PTE_R);
    init_range_pte(kl_pgtbl, (uint64)ETEXT, (uint64)ETEXT, PHYSTOP - (uint64)ETEXT, PTE_W | PTE_R);
    init_range_pte(kl_pgtbl, TRAMPOLINE, (uint64)trampoline, PGSIZE, PTE_X | PTE_R);

    // 每个进程准备一个页表（加一个防止泄露的页）
}

// 初始化页表项，建立三层页表
int init_pte(pagetable_t pagetable, uint64 va, uint64 pa, int32 perm)
{
    for (int level = 2; level > 0; level--)
    {
        pte_t *pte_p = &pagetable[PX(level, va)]; // 虚拟地址的L(level)对应的页表项地址
        if (*pte_p & PTE_V)
        { // 直接进入下一层
            pagetable = (pagetable_t)PTE2PA(*pte_p);
        }
        else
        {
            pagetable = (pagetable_t)kmem_alloc();
            if (pagetable == 0) // 初始化下一层page dirctory
                return -1;
            memset(pagetable, 0, PGSIZE);
            *pte_p = PA2PTE(pagetable) | PTE_V;
        }
    }
    pagetable[PX(0, va)] = PA2PTE(pa) | PTE_V | perm;
    return 0;
}

// 初始化范围虚拟地址的页表项
int init_range_pte(pagetable_t pagetable, uint64 va, uint64 pa, uint64 size, int perm)
{
    uint64 start_va = PGROUNDDOWN(va);
    uint64 end_va = PGROUNDDOWN(va + size - 1);
    while (1)
    {
        if (init_pte(pagetable, start_va, pa, perm) == -1)
            return -1;
        if (start_va == end_va) // 这样的写法防止start_va越界
            return 0;
        start_va += PGSIZE;
        pa += PGSIZE;
    }
}

// 释放整张页表
void free_pgtbl_pte(pagetable_t pagetable)
{
    for (int i = 0; i < PDSIZE; i++)
    {
        pte_t *pte_p = &pagetable[i];
        if (!(*pte_p & PTE_V))
            continue;
        if ((*pte_p & (PTE_R | PTE_W | PTE_X)) == 0)
            free_pgtbl_pte((pagetable_t)PTE2PA(*pte_p));
        else
            kmem_free((uint64)PTE2PA(*pte_p));
    }
    kmem_free((uint64)pagetable);
}
// 只解除叶子节点pte的映射
void unmap_leaf_pte(pagetable_t pagetable)
{
    for (int i = 0; i < PDSIZE; i++)
    {
        pte_t *pte_p = &pagetable[i];
        if (!(*pte_p & PTE_V))
            continue;
        if ((*pte_p & (PTE_R | PTE_W | PTE_X)) == 0)
            unmap_leaf_pte((pagetable_t)PTE2PA(*pte_p));
        else
            *pte_p = 0;
    }
}

// 启用页表
void turn_on_page(void)
{
    w_satp(MAKE_SATP(kl_pgtbl));
    sfence_vma();
}

// 仅用于调试:打印虚拟地址对应的页表项
pte_t *find_pte(pagetable_t pagetable, uint64 va)
{
    for (int level = 2; level > 0; level--)
    {
        pte_t *pte_p = &pagetable[PX(level, va)];
        if (*pte_p & PTE_V)
        {
            pagetable = (pagetable_t)PTE2PA(*pte_p);
        }
        else
            return 0;
    }
    return &pagetable[PX(0, va)];
}

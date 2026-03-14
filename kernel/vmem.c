#include"vmem.h"


extern char ETEXT[];




static int
is_kva_in_phys_range(uint64 kva)
{
    // 如果你的 PTE2PA 返回的是“内核虚拟地址 = KERNBASE + 物理地址”，
    // 那么这里就检查 kva 是否落在 [KERNBASE, KERNBASE+PHYSTOP) 范围内。
    // uint64 kb = (uint64)KERNBASE;
    // uint64 top = (uint64)KERNBASE + (uint64)PHYSTOP;
    // return kva >= kb && kva + PGSIZE <= top;
    return 1;
}

// 检查一个 PTE 是否“组合合法”
static int
is_pte_flags_legal(pte_t pte)
{
    if ((pte & PTE_V) == 0) {
        // 无效项，不再深究
        return 1;
    }

    int r = (pte & PTE_R) != 0;
    int w = (pte & PTE_W) != 0;
    int x = (pte & PTE_X) != 0;

    // R/W/X 都为 0：只能作为 non-leaf（下级页表指针）
    if (!r && !w && !x) {
        return 1;
    }

    // W=1 必须伴随 R=1
    if (w && !r)
        return 0;

    // 其余组合（R/X/U/G/A/D 等）由上层策略决定，这里不限制
    return 1;
}

// 递归检查一棵页表树：level=2 是根，level=0 是叶子
static int
check_pagetable_rec(pagetable_t pt, int level, int depth_limit)
{
    if (depth_limit <= 0)
        return 0; // 防止循环引用页表导致无限递归

    // pt 本身必须页对齐
    if (((uint64)pt & (PGSIZE - 1)) != 0) {
        myprintf("check_pagetable: pt %p not page aligned\n", pt);
        return 0;
    }

    for (int i = 0; i < 512; i++) {
        pte_t pte = pt[i];

        if ((pte & PTE_V) == 0) {
            continue; // 无效项，跳过
        }

        if (!is_pte_flags_legal(pte)) {
            myprintf("check_pagetable: illegal flags in PTE %d at level %d: %p\n",
                     i, level, pte);
            return 0;
        }

        uint64 child = PTE2PA(pte);   // 这里假定返回“可解引用的 KVA”

        if (level > 0) {
            // 非叶子页表：如果 R/W/X 都为 0，应该指向下一层页表
            int r = (pte & PTE_R) != 0;
            int w = (pte & PTE_W) != 0;
            int x = (pte & PTE_X) != 0;

            if (!r && !w && !x) {
                // 指向下一层页表
                if ((child & (PGSIZE - 1)) != 0) {
                    myprintf("check_pagetable: child pt not aligned, pte %p, child %p\n",
                             pte, child);
                    return 0;
                }
                if (!is_kva_in_phys_range(child)) {
                    myprintf("check_pagetable: child pt out of phys range, child %p\n",
                             child);
                    return 0;
                }
                // 递归检查下一层
                if (!check_pagetable_rec((pagetable_t)child, level - 1, depth_limit - 1))
                    return 0;
            } else {
                // 在高层出现叶子映射（大页），在你自己的实现中是否允许？
                // 如果你目前只实现 4KB 页，可以禁止它：
                myprintf("check_pagetable: unexpected leaf at level %d: pte %p\n",
                         level, pte);
                return 0;
            }
        } else {
            // level == 0：叶子 PTE，child 是映射到的物理页（以 KVA 表示）
            if ((child & (PGSIZE - 1)) != 0) {
                myprintf("check_pagetable: leaf pa not aligned, pte %p, pa %p\n",
                         pte, child);
                return 0;
            }
            if (!is_kva_in_phys_range(child)) {
                myprintf("check_pagetable: leaf pa out of phys range: %p\n", child);
                return 0;
            }
        }
    }

    return 1;
}

// 对外导出的检查函数：true 表示大致合法
int
check_kl_pgtbl(void)
{
    if (kl_pgtbl == 0) {
        myprintf("check_kl_pgtbl: kl_pgtbl is NULL\n");
        return 0;
    }
    if (((uint64)kl_pgtbl & (PGSIZE - 1)) != 0) {
        myprintf("check_kl_pgtbl: kl_pgtbl %p not page aligned\n", kl_pgtbl);
        return 0;
    }

    // 根页表要落在合法的物理映射范围里
    if (!is_kva_in_phys_range((uint64)kl_pgtbl)) {
        myprintf("check_kl_pgtbl: kl_pgtbl %p not in phys range\n", kl_pgtbl);
        return 0;
    }

    // Sv39：3 级页表，根是 level=2
    if (!check_pagetable_rec(kl_pgtbl, 2, 10)) {
        myprintf("check_kl_pgtbl: recursive check failed\n");
        return 0;
    }

    myprintf("check_kl_pgtbl: pagetable seems structurally OK\n");
    return 1;
}

pagetable_t kl_pgtbl;

//初始化虚拟地址配置
void init_vmem(void){
    kl_pgtbl=(pagetable_t)kmem_alloc();
    if(kl_pgtbl == 0){
        myprintf("alloc kernel page failed\n");
        while(1){}
    }
    init_range_pte(kl_pgtbl,UART0,UART0,PGSIZE,PTE_W|PTE_R);
    init_range_pte(kl_pgtbl,KERNBASE,KERNBASE,(uint64)ETEXT-KERNBASE,PTE_X|PTE_R);
    init_range_pte(kl_pgtbl,(uint64)ETEXT,(uint64)ETEXT,PHYSTOP-(uint64)ETEXT,PTE_W|PTE_R);
}

//初始化页表项，建立三层页表
int init_pte(pagetable_t pagetable,uint64 va,uint64 pa,int32 perm){
    for(int level=2;level>0;level--){
        pte_t* pte_p = &pagetable[PX(level,va)]; //虚拟地址的L(level)对应的页表项地址
        if(*pte_p & PTE_V){ // 直接进入下一层
            pagetable=(pagetable_t)PTE2PA(*pte_p);
        }else{  
            pagetable=(pagetable_t)kmem_alloc();
            if(pagetable == 0) // 初始化下一层page dirctory
                return -1;
            memset(pagetable,0,PGSIZE);
            *pte_p = PA2PTE(pagetable) | PTE_V ;
        }
    }
    pagetable[PX(0,va)]=PA2PTE(pa) | PTE_V | perm;
    return 0;
}

//初始化范围虚拟地址的页表项
void init_range_pte(pagetable_t pagetable,uint64 va,uint64 pa,uint64 size,int perm){
    uint64 start_va=PGROUNDDOWN(va);
    uint64 end_va=PGROUNDDOWN(va+size-1);
    while(1){
        if(init_pte(pagetable,start_va,pa,perm) == -1){
            myprintf("init va:%p",va);
            while(1){}
        }
        if(start_va == end_va) //这样的写法防止start_va越界 
            return;
        start_va+=PGSIZE;
        pa+=PGSIZE;
    }
}

//启用页表
void turn_on_page(void){
    if (!check_kl_pgtbl()) {
        myprintf("turn_on_page: kl_pgtbl invalid, stop\n");
        while(1) { }
    }
    w_satp(MAKE_SATP(kl_pgtbl));
    sfence_vma();
}

pte_t* find_pte(pagetable_t pagetable,uint64 va){
    for(int level=2;level>0;level--){
        pte_t* pte_p=&pagetable[PX(level,va)];
        if((*pte_p & PTE_V) == 0)
            return 0;
        pagetable=(pagetable_t)PTE2PA(*pte_p);
    }
    return &pagetable[PX(0,va)];
}

void printwalk(pagetable_t pagetable,int dep){
  if(dep>3) return;
  for(int i = 0; i < 512; i++){
    pte_t pte = pagetable[i];
    if((pte & PTE_V) && (pte & (PTE_R|PTE_W|PTE_X)) == 0){
      // this PTE points to a lower-level page table.
      if((uint64)PTE2PA(pte)==0x8000002e){
        for(int j=1;j<dep;j++) myprintf(".. ");
        myprintf("..%d: pte %p pa %p\n",i,pte,PTE2PA(pte));
      }
      
      uint64 child = PTE2PA(pte);
      printwalk((pagetable_t)child,dep+1);
    } else if(pte & PTE_V){     
      if((uint64)PTE2PA(pte)==0x8000002e){
        for(int j=1;j<dep;j++) myprintf(".. ");
        myprintf("..%d: pte %p pa %p\n",i,pte,PTE2PA(pte));
      }
    }
  }
}

void debug_uart_va(pagetable_t pt) {
    uint64 va = UART0;  // 你在 C 里用来访问 UART 的那个宏
    pte_t *pte = find_pte(pt, va);
    if (!pte) {
        myprintf("no PTE for va=0x%lx (UART0 macro)\n", va);
    } else {
        myprintf("UART0 macro va=0x%lx -> pte=0x%lx pa=0x%lx\n",
                 va, *pte, PTE2PA(*pte));
    }
}
void vmprint(pagetable_t pagetable){
  myprintf("page table %p\n",pagetable);
  printwalk(pagetable,1);
  debug_uart_va(pagetable);
}

pte_t *
walk(pagetable_t pagetable, uint64 va)
{
  for(int level = 2; level > 0; level--) {
    pte_t *pte = &pagetable[PX(level, va)];
    if(*pte & PTE_V) {
      pagetable = (pagetable_t)PTE2PA(*pte);
    } else {
      return 0;
    }
  }
  return &pagetable[PX(0, va)];
}
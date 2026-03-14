#include"vmem.h"


extern char ETEXT[];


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
    uint64 satp_val = MAKE_SATP(kl_pgtbl);
    myprintf(" satp=0x%lx, kl_pgtbl=0x%lx\n", satp_val, (uint64)kl_pgtbl);
    // w_satp(MAKE_SATP(kl_pgtbl));
    w_satp((uint64)kl_pgtbl);
    sys_uart_putc('1');
    sfence_vma();
    sys_uart_putc('2');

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
      if((uint64)PTE2PA(pte)==KERNBASE){
        for(int j=1;j<dep;j++) myprintf(".. ");
        myprintf("..%d: pte %p pa %p\n",i,pte,PTE2PA(pte));
      }
      
      uint64 child = PTE2PA(pte);
      printwalk((pagetable_t)child,dep+1);
    } else if(pte & PTE_V){     
      if((uint64)PTE2PA(pte)==KERNBASE){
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
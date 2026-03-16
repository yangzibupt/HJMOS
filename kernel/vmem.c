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
    w_satp(MAKE_SATP(kl_pgtbl));
    sfence_vma();
}

//仅用于调试:打印虚拟地址对应的页表项
pte_t* find_pte(pagetable_t pagetable,uint64 va){
    for(int level=2;level>0;level--){
        pte_t* pte_p=&pagetable[PX(level,va)];
        if(*pte_p & PTE_V){
            pagetable = (pagetable_t)PTE2PA(*pte_p);
        }
    }
    return &pagetable[PX(0,va)];
}

uint64 va_from_pa(pagetable_t pagetable, uint64 pa){
    for(int level=2; level>0; level--){
        for(int i=0; i<PDSIZE; i++){
            if((pagetable[i] & PTE_V) == 0)
                continue;
            uint64 next_pa = PTE2PA(pagetable[i]);
            uint64 va = va_from_pa((pagetable_t)next_pa, pa);
            if(va != 0){
                return ((uint64)i << PXSHIFT(level)) | (va & (PGSIZE - 1));
            }
        }
    }
    for(int i=0; i<PDSIZE; i++){
        if((pagetable[i] & PTE_V) && (pagetable[i] & (PTE_R|PTE_W|PTE_X))){
            if(PTE2PA(pagetable[i]) == pa){
                return (uint64)i << PGSHIFT;
            }
        }
    }
    return 0;
}

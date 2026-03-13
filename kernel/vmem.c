#include"vmem.h"


extern char ETEXT[];

pagetabe_t kl_pgtbl;


//初始化虚拟地址配置
void init_vmem(void){
    if(kl_pgtbl=(pagetabe_t)kmem_alloc() == 0){
        myprintf("alloc kernel page failed\n");
        while(1){}
    }
    init_range_pte(kl_pgtbl,UART0,UART0,PGSIZE,PTE_W|PTE_R);
    init_range_pte(kl_pgtbl,KERNBASE,KERNBASE,(uint64)ETEXT-KERNBASE,PTE_X|PTE_R);
    init_range_pte(kl_pgtbl,(uint64)ETEXT,(uint64)ETEXT,PHYSTOP-(uint64)ETEXT,PTE_W|PTE_R);
}

//初始化页表项，建立三层页表
int init_pte(pagetabe_t pagetable,uint64 va,uint64 pa,int32 perm){
    for(int level=2;level>0;level--){
        pte_t* pte_p = &pagetable[PX(level,va)]; //虚拟地址的L(level)对应的页表项地址
        if(pte_p)  
            return -1;
        if(*pte_p & PTE_V){ // 直接进入下一层
            pagetable=PTE2PA(*pte_p);
        }else{  
            if(pagetable=(pagetabe_t)kmem_alloc() == 0) // 初始化下一层page dirctory
                return -1;
            *pte_p = PA2PTE(pagetable) | PTE_V ;
        }
    }
    pagetabe[PX(0,va)]=PA2PTE(pa) | PTE_V | perm;
}

//初始化范围虚拟地址的页表项
void init_range_pte(pagetable_t pagetable,uint64 va,uint64 pa,uint64 size,int perm){
    uint64 start_va=PGROUNDDOWN(va);
    uint64 end_va=PGROUNDDOWN(va+size-1);
    while(1){
        if(init_pte(pagetable,va,size,pa,perm) == -1){
            myprintf("init va:%p",va);
            while(1){}
        }
        if(start_va == end_va) //这样的写法防止start_va越界 
            return;
        start_va+=PGSIZE;
        pa+=PGSIZE;
    }
}

void turn_on_page(void){
    w_satp(MAKE_SATP(kernel_pagetable));
    sfence_vma();
}
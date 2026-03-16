#include"riscv.h"
#include"kmem.h"
#include"string.h"
#include"vmem.h"
#include"myprintf.h"
#include"riscv.h"
void print_pte(pte_t pte) {
    myprintf("PTE: 0x%lx\n", pte);
    myprintf("  V=%ld R=%ld W=%ld X=%ld U=%ld G=%ld A=%ld D=%ld\n",
        !!(pte & PTE_V),
        !!(pte & PTE_R),
        !!(pte & PTE_W),
        !!(pte & PTE_X),
        !!(pte & PTE_U),
        !!(pte & PTE_G),
        !!(pte & PTE_A),
        !!(pte & PTE_D)
    );
}
//在这里测试

void test(){
    uint64* va[8];
    pte_t* pte_p;
    for(int i=0;i<8;i++){
        va[i] = (uint64*)kmem_alloc();
        pte_p = find_pte(kl_pgtbl,(uint64)va[i]);
        *pte_p &= (~PTE_A);
        myprintf("va[%d]: ",i);
        print_pte(*pte_p);
    }
    sfence_vma();
    va[0][1]=1;
    va[2][2]=1;
    va[5][3]=1;
    myprintf("执行:sfence_vma();\nva[0][1]=1;\nva[2][2]=1;\nva[5][3]=1;\n") ;
    for(int i=0;i<8;i++){
        pte_p = find_pte(kl_pgtbl,(uint64)va[i]);
        myprintf("va[%d]: ",i);
        print_pte(*pte_p);
    }
    
    myprintf("\n？？？？？kl调试？？？？？:\n");
    for(int i=0; i<8; i++){
        pte_p = find_pte(kl_pgtbl, (uint64)va[i]);
        uint64 pa = PTE2PA(*pte_p);
        uint64 va_found = va_from_pa(kl_pgtbl, pa);
        myprintf("va[%d]: PA=%p -> VA=%p %s\n", i, pa, va_found, 
                 va_found == (uint64)va[i] ? "✓" : "✗");
    }
}
/*
gdb-multiarch kernel/kernel

target remote localhost:1234

ni
x/3i $pc
ni
x/i $pc
*/
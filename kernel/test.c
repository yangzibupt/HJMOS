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

void debug_print_state(void){
    sys_uart_putc('1');
    uint64 satp = r_satp();
    sys_uart_putc('2');
    // uint64 mstatus = r_mstatus();
    sys_uart_putc('3');
    uint64 sstatus = r_sstatus();
    sys_uart_putc('4');
    myprintf("satp    = 0x%lx\n", satp);
    // myprintf("mstatus = 0x%lx\n", mstatus);/
    myprintf("sstatus = 0x%lx\n", sstatus);
}
//在这里测试

void test(){
    debug_print_state();
    char* va=(char*)kmem_alloc();
    
    pte_t *pte_p = find_pte(kl_pgtbl,(uint64)va);
    print_pte(*pte_p);
    va[0]='c';
    va[2]='c';
    va[7]='c';
    va[17]='c';
    myprintf("va[0]: ");
    pte_p = find_pte(kl_pgtbl,(uint64)va);
    print_pte(*pte_p);
    myprintf("va[1]: ");
    pte_p = find_pte(kl_pgtbl,(uint64)va+1);
    print_pte(*pte_p);
    myprintf("va[2]: ");
    pte_p = find_pte(kl_pgtbl,(uint64)va+2);
    print_pte(*pte_p);
    myprintf("va[3]: ");
    pte_p = find_pte(kl_pgtbl,(uint64)va+3);
    print_pte(*pte_p);
    debug_print_state();
}
/*
gdb-multiarch kernel/kernel
(gdb) set architecture riscv:rv64
(gdb) target remote localhost:1234
*/
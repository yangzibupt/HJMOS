#ifdef NCPU
#define NCPU 8
#endif

.section .text           
    .global _entry       
_entry:
    la sp, stack0_top   
    call start          
spin:                   
    j spin

.section .bss           
.align 16               
stack0:
    .space 4096         
stack0_top:
/*
链接器脚本，大家可以不用去学
*/
OUTPUT_ARCH("riscv")
ENTRY(_entry) /*入口为_entry*/

SECTIONS{
    . = 0x80000000;/*起始地址*/
    .text : {
        *(.text .text.)/*合并text段，后续略*/
    }
    .rodata : {
        *(.rodata .rodata.)
    }
    .data : {
        *(.data .data.)
    }
    .bss : {
        *(.bss .bss.)
        *(COMMON)
    }
    PROVIDE(END = .);
}
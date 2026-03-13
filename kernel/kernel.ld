SECTIONS {
  . = 0x80000000;

  .text : {
    *(.text .text.*)
    PROVIDE(ETEXT = .);
  }

  .rodata : {
    *(.rodata .rodata.*)
  }

  .data : {
    *(.data .data.*)
    *(.sdata .sdata.*)
    *(.srodata .srodata.*)
  }

  .bss : {
    *(.bss .bss.*)
    *(.sbss .sbss.*)
    *(COMMON)
  }

  PROVIDE(END = .);
}
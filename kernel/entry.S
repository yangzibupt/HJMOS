#汇编入口,qemu模拟器会先进入这里 

.section .text           #汇编中的test段,用于存放运行代码,后省略此注释
    .global _entry       #导出_entry全局可见,让连接器能够识别入口
_entry:
    la sp, stack0_top   #设置栈指针
    call start          #跳到c代码中的start()
spin:                   #start如果返回就死循环,防止跑飞
    j spin

.section .bss           #汇编中的bss段,存放程序中未初始化的全局变量的内存区域,后省略此注释
.align 16               #16字节对齐,后省略此注释
stack0:
    .space 4096         #表示预留4096字节的空间
stack0_top:
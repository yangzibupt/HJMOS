#include "syscall.h"

extern uint64 sys_testvirtio(void);

static uint64 (*syscalls[])(void) = {
    [SYS_testvirtio] sys_testvirtio,

};

void syscall(void)
{
    struct proc *p = myproc();
    int num = p->trapframe->a7; // RISC-V 中 a7 寄存器存放系统调用号
    if (num > 0 && num < sizeof(syscalls) / sizeof(syscalls[0]) && syscalls[num])
    {
        p->trapframe->a0 = syscalls[num](); // 返回值放到 a0
    }
    else
    {
        myprintf("unknown syscall %d from pid %d\n", num, p->pid);
        p->trapframe->a0 = -1;
    }
}

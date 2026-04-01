#include "types.h"
#include "spinlock.h"
#include "riscv.h"
#include <stdarg.h>
#include "uart.h"
#include "kmem.h"
#include "uservmem.h"
#include "myprintf.h"
#include "trap.h"
#include "proc.h"
#include "virtio.h"
#include "syscall.h"
#include "exe.h"

#define MAXPATH 128
#define MAXARG 32
#define NELEM(x) (sizeof(x) / sizeof((x)[0]))
uint64 sys_exec(void)
{
    char path[MAXPATH], *argv[MAXARG];
    int i;
    uint64 uargv, uarg;

    argstr(0, path, MAXPATH);
    argaddr(1, &uargv);

    memset(argv, 0, sizeof(argv));
    for (i = 0;; i++)
    {
        if (i >= (int)NELEM(argv))
            goto bad;
        if (fetchaddr(uargv + sizeof(uint64) * i, (uint64 *)&uarg) < 0)
            goto bad;
        if (uarg == 0)
        {
            argv[i] = 0;
            break;
        }
        argv[i] = (char *)kmem_alloc();
        if (argv[i] == 0)
            goto bad;
        if (fetchstr(uarg, argv[i], PGSIZE) < 0)
            goto bad;
    }
    int ret = exec(path, argv);
    for (i = 0; i < (int)NELEM(argv) && argv[i] != 0; i++)
        kmem_free((uint64)argv[i]);
    return ret;
bad:
    for (i = 0; i < (int)NELEM(argv) && argv[i] != 0; i++)
        kmem_free((uint64)argv[i]);
    return -1;
}

uint64 sys_exit(void)
{
    struct proc *p = myproc();
    p->killed = 1;
    p->state = ZOMBIE;
    free_user_pagetable(p->user_pgtbl);
    return 0;
}

uint64 sys_print(void)
{
    char buf[512];
    argstr(0, buf, 512);
    myprintf("%s", buf);
    return 0;
}

uint64 sys_fork(void)
{
    struct proc *p = myproc();
    struct proc *np = proc_alloc();
    if (np == 0)
        return -1;
    if (uvmcopy(p->user_pgtbl, np->user_pgtbl, p->sz) == 0)
    {
        free_user_pagetable(p->user_pgtbl);
        release_lock(&np->lock);
        return -1;
    }
    release_lock(&np->lock);
    *(np->trapframe) = *(p->trapframe);
    np->trapframe->a0 = 0;
    np->sz = p->sz;
    int pid;
    acquire_lock(&np->lock);
    np->state = RUNNABLE;
    np->father = p;
    pid = np->pid;
    release_lock(&np->lock);
    return pid;
}
extern struct proc procs[NPROC];
extern spinlock_t wait_lock;
uint64 sys_wait(void)
{
    acquire_lock(&wait_lock);
    int havechild = 0;
    while (1)
    {
        for (int i = 0; i < NPROC; i++)
        {
            if (procs[i].father == myproc())
            {
                havechild = 1;
                acquire_lock(&procs[i].lock);
                if (procs[i].state == ZOMBIE)
                {
                    procs[i].state = UNUSED;
                    free_user_pagetable(procs[i].user_pgtbl);
                    release_lock(&procs[i].lock);
                    release_lock(&wait_lock);
                    return 0;
                }
                release_lock(&procs[i].lock);
            }
        }
        if (havechild == 0)
            return -1;
    }
}

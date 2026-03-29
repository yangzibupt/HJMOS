#include "proc.h"

struct proc procs[NPROC];
spinlock_t pid_lock;

extern char trampoline[]; // trampoline.S
extern void forkret(void);

int nextpid = 1;

struct proc *myproc(void)
{
    struct cpu *cpu = mycpu();
    return cpu->proc;
}

// 初始化进程的pid锁，为kstack分配空间并建立映射
void init_proc(void)
{
    for (int i = 0; i < NPROC; i++)
    {
        uint64 pa = (uint64)kmem_alloc();
        if (pa == 0)
            panic("kmem_alloc");
        uint64 va = KSTACK(i);
        procs[i].kstack = va;
        init_range_pte(kl_pgtbl, va, pa, PGSIZE, PTE_W | PTE_R);
    }
    init_lock(&pid_lock);
    for (int i = 0; i < NPROC; i++)
    {
        init_lock(&procs[i].lock);
    }
}

// 申请并映射进程页表，失败返回0
pagetable_t proc_pagetable(struct proc *proc)
{
    pagetable_t user_pgtbl;
    user_pgtbl = (pagetable_t)kmem_alloc();
    if (user_pgtbl == 0)
        return 0;
    if (init_range_pte(user_pgtbl, TRAMPOLINE, (uint64)trampoline, PGSIZE, PTE_R | PTE_X) < 0)
    {
        free_pgtbl_pte(user_pgtbl);
        return 0;
    }
    if (init_range_pte(user_pgtbl, TRAPFRAME, (uint64)proc->trapframe, PGSIZE, PTE_R | PTE_W) < 0)
    {
        unmap_leaf_pte(user_pgtbl);
        free_pgtbl_pte(user_pgtbl);
        return 0;
    }
    return user_pgtbl;
}
// 初始化state pid trapframe user_pgtbl context
struct proc *proc_alloc(void)
{
    for (int i = 0; i < NPROC; i++)
    {
        acquire_lock(&procs[i].lock);
        if (procs[i].state == UNUSED)
        {
            procs[i].state = USED;
            acquire_lock(&pid_lock);
            procs[i].pid = nextpid;
            nextpid++;
            release_lock(&pid_lock);
            procs[i].trapframe = (struct trapframe *)kmem_alloc();
            procs[i].user_pgtbl = proc_pagetable(&procs[i]);
            memset(&procs[i].context, 0, sizeof(struct context));
            procs[i].context.ra = (uint64)forkret; // 的第一次切到这个进程时调用forkret
            procs[i].context.sp = procs[i].kstack + PGSIZE;
            return &procs[i];
        }
        else
            release_lock(&procs[i].lock);
    }
    return 0;
}
unsigned char numloop_bin[] = {
    0x37, 0x06, 0x00, 0x10, 0x01, 0x44, 0x22, 0x85, 0xef, 0x00, 0x40, 0x04,
    0x93, 0x06, 0x00, 0x02, 0xef, 0x00, 0x40, 0x01, 0xef, 0x00, 0x00, 0x02,
    0x05, 0x04, 0x93, 0x02, 0x90, 0x3e, 0xe3, 0x44, 0x54, 0xfe, 0xcd, 0xb7,
    0x03, 0x47, 0x56, 0x00, 0x13, 0x77, 0x07, 0x02, 0x65, 0xdf, 0x23, 0x00,
    0xd6, 0x00, 0x82, 0x80, 0x13, 0x0e, 0x00, 0x19, 0xbd, 0x6e, 0x9b, 0x8e,
    0x0e, 0xa6, 0xfd, 0x1e, 0xe3, 0x9f, 0x0e, 0xfe, 0x7d, 0x1e, 0xe3, 0x19,
    0x0e, 0xfe, 0x82, 0x80, 0x01, 0x11, 0x06, 0xec, 0x26, 0xe8, 0x4a, 0xe4,
    0xaa, 0x84, 0x01, 0x49, 0x99, 0xcc, 0xa9, 0x42, 0x33, 0xf3, 0x54, 0x02,
    0xb3, 0xd4, 0x54, 0x02, 0x13, 0x03, 0x03, 0x03, 0xb3, 0x03, 0x21, 0x01,
    0x23, 0x80, 0x63, 0x00, 0x05, 0x09, 0xe5, 0xf4, 0x31, 0xa0, 0x13, 0x03,
    0x00, 0x03, 0x23, 0x00, 0x61, 0x00, 0x05, 0x49, 0x7d, 0x19, 0x63, 0x49,
    0x09, 0x00, 0xb3, 0x03, 0x21, 0x01, 0x83, 0xc6, 0x03, 0x00, 0xef, 0xf0,
    0x7f, 0xf9, 0xfd, 0xb7, 0x22, 0x69, 0xc2, 0x64, 0xe2, 0x60, 0x05, 0x61,
    0x82, 0x80};
// 初始化第一个进程（之后其他进程挂载到子进程）
extern void test();
extern char ETEXT[];
void init_userproc(void)
{
    myprintf("%d\n", sizeof(numloop_bin));
    struct proc *p[NPROC];
    for (int i = 0; i < 10; i++)
    {
        p[i] = proc_alloc();
        /**/ init_range_pte(p[i]->user_pgtbl, UART0, UART0, PGSIZE, PTE_W | PTE_R | PTE_U);
        /**/ init_range_pte(p[i]->user_pgtbl, PLIC, PLIC, 0x400000, PTE_R | PTE_W | PTE_U);
        /**/ init_range_pte(p[i]->user_pgtbl, VIRTIO0, VIRTIO0, PGSIZE, PTE_R | PTE_W | PTE_U);
        /**/ init_range_pte(p[i]->user_pgtbl, KERNBASE, KERNBASE, (uint64)ETEXT - KERNBASE, PTE_X | PTE_R | PTE_U);
        /**/ init_range_pte(p[i]->user_pgtbl, (uint64)ETEXT, (uint64)ETEXT, PHYSTOP - (uint64)ETEXT, PTE_W | PTE_R | PTE_U);

        // uvminit(p[i]->user_pgtbl,(uint8*)numloop_bin,sizeof(numloop_bin));

        /**/ char *ustack = kmem_alloc();
        /**/ memset(ustack, 0, PGSIZE);
        /**/ p[i]->trapframe->epc = (uint64)test;
        /**/ p[i]->trapframe->sp = (uint64)ustack + PGSIZE;

        p[i]->state = RUNNABLE;
        // p[i]->trapframe->epc=0;
        // p[i]->trapframe->sp=PGSIZE;//一页的栈空间
        release_lock(&p[i]->lock);
    }
}

// fork返回，第一个进程的入口暂时设为这个
void forkret(void)
{
    release_lock(&myproc()->lock);
    usertrapret();
}

// 内核逻辑层入口，目前先测试打印能力
#include "types.h"
#include "spinlock.h"
#include "riscv.h"
#include <stdarg.h>
#include "uart.h"
#include "kmem.h"
#include "vmem.h"
#include "myprintf.h"
#include "trap.h"
#include "proc.h"
#include "virtio.h"
#include "flash.h"
extern void bcache_init();

volatile int32 inited = 0;
volatile int32 started = 0;
spinlock_t inited_lock;
void main(void)
{
    if (r_tp() == 0)
    { // boot hart需要初始化的
        init_uart();
        init_printf();
        init_kmem();
        init_vmem();
        init_proc();
        turn_on_page();
        init_traphartid();
        plicinit();
        plicinithart();
        flashinit();
        virtio_disk_init();
        bcache_init();
        init_userproc();
        __sync_synchronize();
        init_lock(&inited_lock);
        acquire_lock(&inited_lock);
        inited++;
        release_lock(&inited_lock);
    }
    else
    {
        while (inited == 0)
        {
        }
        turn_on_page();
        init_traphartid();
        plicinithart();
        __sync_synchronize();
        acquire_lock(&inited_lock);
        inited++;
        release_lock(&inited_lock);
    }

    if (r_tp() == 0)
    {
        while (1)
        {
            acquire_lock(&inited_lock);
            if (inited == NCPU)
            {
                printlogo();
                started = 1;
                break;
            }
            release_lock(&inited_lock);
        }
    }
    else
    {
        while (1)
        {
            if (started == 1)
                break;
        }
    }
    scheduler();

    while (1)
    {
    }
}
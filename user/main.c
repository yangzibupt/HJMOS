#include "kernel/myprintf.h"
#include "kernel/types.h"
#include "lib.h"
int main()
{
    int pid = fork();
    if (pid == 0)
    {
        // 子进程
        print("I am child\n");
        exit();
    }
    else
    {
        // 父进程
        print("I am father!\n");
        wait();
        print("child done\n");
    }
    exit();
}
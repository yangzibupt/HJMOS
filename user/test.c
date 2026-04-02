#include "userlib.h"
#include "userio.h"

// 测试 1：基本 fork + exit + wait 回收
void test_basic_wait()
{
    printf("=== Test 1: Basic fork/exit/wait ===\n");
    int pid = fork();
    if (pid == 0)
    {
        printf("  child (will exit now)\n");
        exit();
    }
    int wpid = wait();
    printf("  parent: wait returned %d (forked %d)\n", wpid, pid);
    if (wpid == pid)
        printf("  [PASS] basic wait\n");
    else
        printf("  [FAIL] basic wait\n");
}

// 测试 2：多个子进程全部回收
void test_multiple_children()
{
    printf("=== Test 2: Multiple children ===\n");
    int pids[3];
    for (int i = 0; i < 3; i++)
    {
        pids[i] = fork();
        if (pids[i] == 0)
        {
            printf("  child %d exiting\n", i);
            exit();
        }
    }
    // 回收 3 个子进程
    for (int i = 0; i < 3; i++)
    {
        int wpid = wait();
        printf("  wait returned %d\n", wpid);
    }
    // 再次 wait 应该返回 -1（没有子进程了）
    int wpid = wait();
    if (wpid == -1)
        printf("  [PASS] no more children, wait returned -1\n");
    else
        printf("  [FAIL] expected -1, got %d\n", wpid);
}

// 测试 3：孤儿进程托管给 init
// 父进程 fork 出子进程，子进程再 fork 出孙进程
// 父进程退出 → 孙进程应被托管给 init → init 的 wait 回收
void test_orphan()
{
    printf("=== Test 3: Orphan reparenting ===\n");
    int pid = fork();
    if (pid == 0)
    {
        // 子进程
        int gpid = fork();
        if (gpid == 0)
        {
            // 孙进程：等一会儿再退出，确保"子进程"先退出
            // 没有 sleep 系统调用，用忙等代替
            for (volatile int i = 0; i < 5000000; i++)
                ;
            printf("  grandchild exiting (should be adopted by init)\n");
            exit();
        }
        // 子进程立即退出，孙进程变成孤儿
        printf("  child exiting, abandoning grandchild %d\n", gpid);
        exit();
    }
    // 父进程（当前 shell 中的测试进程）
    int wpid = wait();
    printf("  parent: wait returned %d (child was %d)\n", wpid, pid);
    printf("  [INFO] grandchild is now orphan, init should reap it\n");
    printf("  [PASS] if no zombie remains (check with debug)\n");
}

// 测试 4：fork 炸弹保护 — 确认 proc slot 能被回收复用
void test_slot_reuse()
{
    printf("=== Test 4: Proc slot reuse ===\n");
    for (int round = 0; round < 10; round++)
    {
        int pid = fork();
        if (pid == 0)
        {
            exit();
        }
        if (pid == -1)
        {
            printf("  [FAIL] fork failed at round %d, slots not reused\n", round);
            return;
        }
        wait();
    }
    printf("  [PASS] 10 rounds of fork/exit/wait succeeded\n");
}

int main()
{
    test_basic_wait();
    test_multiple_children();
    test_orphan();

    // 等一下让孤儿进程退出被 init 回收
    for (volatile int i = 0; i < 10000000; i++)
        ;

    test_slot_reuse();

    printf("\n=== All tests done ===\n");
    debug();
    exit();
}
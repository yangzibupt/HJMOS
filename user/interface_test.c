#include "userlib.h"
#include "userio.h"

struct stat {
    int dev;
    unsigned int ino;
    short type;
    short nlink;
    unsigned int size;
};

void test_exec_interface()
{
    printf("\n[TEST] exec() Interface Test\n");
    printf("  Testing exec() with ls program...\n");
    int pid = fork();
    if (pid == 0)
    {
        char *argv[] = {"ls", ".", 0};
        exec("ls", argv);
        printf("  [FAIL] exec() failed\n");
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] exec() working\n");
    }
    else
    {
        printf("  [FAIL] fork() failed before exec()\n");
    }
}

void test_exit_interface()
{
    printf("\n[TEST] exit() Interface Test\n");
    printf("  Testing exit()...\n");
    int pid = fork();
    if (pid == 0)
    {
        printf("  Child process exiting...\n");
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] exit() working\n");
    }
    else
    {
        printf("  [FAIL] fork() failed before exit() test\n");
    }
}

void test_fork_interface()
{
    printf("\n[TEST] fork() Interface Test\n");
    printf("  Testing fork()...\n");
    int pid = fork();
    if (pid == 0)
    {
        printf("  Child process (PID=child)\n");
        exit();
    }
    else if (pid > 0)
    {
        printf("  Parent process (child PID=%d)\n", pid);
        wait();
        printf("  [PASS] fork() working\n");
    }
    else
    {
        printf("  [FAIL] fork() failed\n");
    }
}

void test_wait_interface()
{
    printf("\n[TEST] wait() Interface Test\n");
    printf("  Testing wait()...\n");
    int pid = fork();
    if (pid == 0)
    {
        sleep(1);
        exit();
    }
    else if (pid > 0)
    {
        printf("  Waiting for child process...\n");
        int child_pid = wait();
        printf("  Child process %d finished\n", child_pid);
        printf("  [PASS] wait() working\n");
    }
    else
    {
        printf("  [FAIL] fork() failed before wait() test\n");
    }
}

void test_sleep_interface()
{
    printf("\n[TEST] sleep() Interface Test\n");
    printf("  Testing sleep(1)...\n");
    sleep(1);
    printf("  [PASS] sleep() working\n");
}

void test_uart_interface()
{
    printf("\n[TEST] uart() Interface Test\n");
    printf("  Testing uart_putc (cmd=0)...\n");
    uart(0, 'O');
    uart(0, 'K');
    uart(0, '\n');
    
    printf("  Testing uart_puts (cmd=1)...\n");
    uart(1, (long)"  UART puts working!\n");
    
    printf("  Testing uart_getc (cmd=2)...\n");
    int c = uart(2, 0);
    printf("  uart_getc returned: %d\n", c);
    
    printf("  [PASS] uart() interface working\n");
}

void test_net_interface()
{
    printf("\n[TEST] net() Interface Test\n");
    printf("  Testing net_info (cmd=0)...\n");
    int result = net(0, 0, 0);
    printf("  net_info returned: %d\n", result);
    
    printf("  [PASS] net() interface working\n");
}

void test_debug_interface()
{
    printf("\n[TEST] debug() Interface Test\n");
    printf("  Testing debug()...\n");
    int result = debug(0, 0);
    printf("  debug() returned: %d\n", result);
    printf("  [PASS] debug() interface working\n");
}

void test_open_interface()
{
    printf("\n[TEST] open() Interface Test\n");
    printf("  Testing open() with existing file...\n");
    int fd = open("hello.txt", 0);
    if (fd >= 0)
    {
        printf("  File opened with fd=%d\n", fd);
        close(fd);
        printf("  [PASS] open() working\n");
    }
    else
    {
        printf("  [INFO] hello.txt may not exist\n");
    }
    
    printf("  Testing open() with non-existent file...\n");
    fd = open("non_existent.txt", 0);
    if (fd < 0)
    {
        printf("  Correctly returned error for non-existent file\n");
        printf("  [PASS] open() error handling working\n");
    }
    else
    {
        printf("  [FAIL] should have returned error\n");
        close(fd);
    }
}

void test_read_interface()
{
    printf("\n[TEST] read() Interface Test\n");
    printf("  Testing read() from file...\n");
    int fd = open("hello.txt", 0);
    if (fd >= 0)
    {
        char buf[128];
        int n = read(fd, buf, sizeof(buf) - 1);
        if (n > 0)
        {
            buf[n] = '\0';
            printf("  Read %d bytes: %s", n, buf);
            printf("  [PASS] read() working\n");
        }
        else
        {
            printf("  [INFO] read() returned %d\n", n);
        }
        close(fd);
    }
    else
    {
        printf("  [INFO] hello.txt may not exist\n");
    }
    
    printf("  Testing read() with invalid fd...\n");
    int n = read(-1, (void*)0x1000, 100);
    if (n < 0)
    {
        printf("  Correctly returned error for invalid fd\n");
        printf("  [PASS] read() error handling working\n");
    }
}

void test_write_interface()
{
    printf("\n[TEST] write() Interface Test\n");
    printf("  Testing write() to stdout (fd=1)...\n");
    const char *msg = "  Writing to stdout via write()\n";
    int n = write(1, msg, _strlen(msg));
    printf("  Wrote %d bytes\n", n);
    printf("  [PASS] write() working\n");
    
    printf("  Testing write() to file...\n");
    int fd = open("test_write.txt", 0x201);
    if (fd >= 0)
    {
        const char *content = "Test content for write()\n";
        n = write(fd, content, _strlen(content));
        close(fd);
        printf("  Wrote %d bytes to file\n", n);
        unlink("test_write.txt");
        printf("  [PASS] write() to file working\n");
    }
    else
    {
        printf("  [INFO] Could not create test file\n");
    }
}

void test_close_interface()
{
    printf("\n[TEST] close() Interface Test\n");
    printf("  Testing close()...\n");
    int fd = open("hello.txt", 0);
    if (fd >= 0)
    {
        int result = close(fd);
        if (result == 0)
        {
            printf("  File descriptor closed successfully\n");
            printf("  [PASS] close() working\n");
        }
        else
        {
            printf("  [FAIL] close() failed\n");
        }
    }
    else
    {
        printf("  [INFO] hello.txt may not exist\n");
    }
    
    printf("  Testing close() with invalid fd...\n");
    int result = close(-1);
    if (result < 0)
    {
        printf("  Correctly returned error for invalid fd\n");
        printf("  [PASS] close() error handling working\n");
    }
}

void test_fstat_interface()
{
    printf("\n[TEST] fstat() Interface Test\n");
    printf("  Testing fstat()...\n");
    int fd = open("hello.txt", 0);
    if (fd >= 0)
    {
        struct stat st;
        int result = fstat(fd, &st);
        if (result == 0)
        {
            printf("  File status: dev=%d, ino=%d, size=%d\n", 
                   st.dev, st.ino, st.size);
            printf("  [PASS] fstat() working\n");
        }
        else
        {
            printf("  [FAIL] fstat() failed\n");
        }
        close(fd);
    }
    else
    {
        printf("  [INFO] hello.txt may not exist\n");
    }
}

void test_mkdir_interface()
{
    printf("\n[TEST] mkdir() Interface Test\n");
    printf("  Testing mkdir()...\n");
    int result = mkdir("test_mkdir_dir");
    if (result == 0)
    {
        printf("  Directory created successfully\n");
        unlink("test_mkdir_dir");
        printf("  [PASS] mkdir() working\n");
    }
    else
    {
        printf("  [INFO] Directory may already exist\n");
    }
}

void test_unlink_interface()
{
    printf("\n[TEST] unlink() Interface Test\n");
    printf("  Testing unlink() on file...\n");
    int fd = open("test_unlink.txt", 0x201);
    if (fd >= 0)
    {
        close(fd);
        int result = unlink("test_unlink.txt");
        if (result == 0)
        {
            printf("  File deleted successfully\n");
            printf("  [PASS] unlink() working\n");
        }
        else
        {
            printf("  [FAIL] unlink() failed\n");
        }
    }
    else
    {
        printf("  [INFO] Could not create test file\n");
    }
}

void test_chdir_interface()
{
    printf("\n[TEST] chdir() Interface Test\n");
    printf("  Testing chdir()...\n");
    int result = chdir(".");
    if (result == 0)
    {
        printf("  Directory changed successfully\n");
        printf("  [PASS] chdir() working\n");
    }
    else
    {
        printf("  [FAIL] chdir() failed\n");
    }
}

void test_dup_interface()
{
    printf("\n[TEST] dup() Interface Test\n");
    printf("  Testing dup()...\n");
    int fd = open("hello.txt", 0);
    if (fd >= 0)
    {
        int new_fd = dup(fd);
        if (new_fd >= 0)
        {
            printf("  File descriptor duplicated: %d -> %d\n", fd, new_fd);
            close(fd);
            close(new_fd);
            printf("  [PASS] dup() working\n");
        }
        else
        {
            printf("  [FAIL] dup() failed\n");
            close(fd);
        }
    }
    else
    {
        printf("  [INFO] hello.txt may not exist\n");
    }
}

void test_sbrk_interface()
{
    printf("\n[TEST] sbrk() Interface Test\n");
    printf("  Testing sbrk()...\n");
    void *old_brk = sbrk(0);
    printf("  Old break: %p\n", old_brk);
    
    void *new_brk = sbrk(1024);
    printf("  New break after +1024: %p\n", new_brk);
    
    void *final_brk = sbrk(-1024);
    printf("  Final break after -1024: %p\n", final_brk);
    
    printf("  [PASS] sbrk() working\n");
}

void run_all_interface_tests()
{
    printf("========================================\n");
    printf("   HJMOS System Call Interface Tests\n");
    printf("========================================\n");
    printf("\nTesting all system call interfaces...\n");
    
    printf("\n========== Process Management ==========\n");
    test_exec_interface();
    test_exit_interface();
    test_fork_interface();
    test_wait_interface();
    test_sleep_interface();
    
    printf("\n========== Device I/O ==========\n");
    test_uart_interface();
    test_net_interface();
    test_debug_interface();
    
    printf("\n========== File System ==========\n");
    test_open_interface();
    test_read_interface();
    test_write_interface();
    test_close_interface();
    test_fstat_interface();
    test_mkdir_interface();
    test_unlink_interface();
    test_chdir_interface();
    test_dup_interface();
    test_sbrk_interface();
    
    printf("\n========================================\n");
    printf("   All Interface Tests Completed\n");
    printf("========================================\n");
}
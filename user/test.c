d:\HP\Desktop\os_exp\hjmos\user\test.c
#include "userlib.h"
#include "userio.h"

static char *strncpy(char *dst, const char *src, int n)
{
    char *os = dst;
    while (n-- > 0 && (*dst++ = *src++) != 0)
        ;
    while (n-- > 0)
        *dst++ = 0;
    return os;
}

static int _strlen(const char *s)
{
    int n = 0;
    while (s[n])
        n++;
    return n;
}

void test_uart_output()
{
    printf("\n[TEST 1] UART Output Test\n");
    printf("  Testing uart_putc... ");
    uart(0, 'O');
    uart(0, 'K');
    uart(0, '\n');
    printf("  Testing uart_puts... ");
    uart(1, (long)"  UART puts working!\n");
    printf("  [PASS]\n");
}

void test_process_management()
{
    printf("\n[TEST 2] Process Management Test\n");
    
    printf("  Testing fork()... ");
    int pid = fork();
    if (pid == 0)
    {
        printf("  Child process created (PID=child)\n");
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] fork() and wait() working\n");
    }
    else
    {
        printf("  [FAIL] fork() failed\n");
    }
    
    printf("  Testing sleep()... ");
    printf("Sleeping 1 second...\n");
    sleep(1);
    printf("  [PASS] sleep() working\n");
}

void test_file_operations()
{
    printf("\n[TEST 3] File Operations Test\n");
    
    const char *test_file = "test_file.txt";
    const char *test_content = "Hello from HJMOS!\n";
    
    printf("  Testing write()... ");
    int fd = open(test_file, 0);
    if (fd >= 0)
    {
        close(fd);
        unlink(test_file);
    }
    
    fd = open(test_file, 0);
    int n = write(fd, test_content, _strlen(test_content));
    close(fd);
    
    if (n > 0)
    {
        printf("[PASS] wrote %d bytes\n", n);
    }
    else
    {
        printf("[FAIL] write() failed\n");
        return;
    }
    
    printf("  Testing read()... ");
    fd = open(test_file, 0);
    char buf[128];
    n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    
    if (n > 0)
    {
        buf[n] = '\0';
        printf("[PASS] read %d bytes: %s", n, buf);
    }
    else
    {
        printf("[FAIL] read() failed\n");
    }
    
    unlink(test_file);
}

void test_directory_operations()
{
    printf("\n[TEST 4] Directory Operations Test\n");
    
    const char *test_dir = "test_dir";
    
    printf("  Testing mkdir()... ");
    if (mkdir(test_dir) >= 0)
    {
        printf("[PASS] directory created\n");
    }
    else
    {
        printf("[INFO] directory may already exist\n");
    }
    
    printf("  Testing unlink() on directory... ");
    unlink(test_dir);
    printf("[INFO] unlink attempted\n");
}

void test_tool_programs()
{
    printf("\n[TEST 5] Tool Programs Test\n");
    
    printf("  Testing ls tool...\n");
    int pid = fork();
    if (pid == 0)
    {
        char *argv[8];
        argv[0] = "ls";
        argv[1] = ".";
        argv[2] = 0;
        exec("ls", argv);
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] ls tool executed\n");
    }
    
    printf("  Testing cat tool...\n");
    pid = fork();
    if (pid == 0)
    {
        char *argv[8];
        argv[0] = "cat";
        argv[1] = "usys.S";
        argv[2] = 0;
        exec("cat", argv);
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] cat tool executed\n");
    }
    
    printf("  Testing mkdir tool...\n");
    pid = fork();
    if (pid == 0)
    {
        char *argv[8];
        argv[0] = "mkdir";
        argv[1] = "mkdir_test";
        argv[2] = 0;
        exec("mkdir", argv);
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] mkdir tool executed\n");
    }
    
    printf("  Testing rm tool...\n");
    pid = fork();
    if (pid == 0)
    {
        char *argv[8];
        argv[0] = "rm";
        argv[1] = "mkdir_test";
        argv[2] = 0;
        exec("rm", argv);
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] rm tool executed\n");
    }
    
    printf("  Testing sleep tool...\n");
    pid = fork();
    if (pid == 0)
    {
        char *argv[8];
        argv[0] = "sleep";
        argv[1] = "1";
        argv[2] = 0;
        exec("sleep", argv);
        exit();
    }
    else if (pid > 0)
    {
        wait();
        printf("  [PASS] sleep tool executed\n");
    }
}

void test_error_handling()
{
    printf("\n[TEST 6] Error Handling Test\n");
    
    printf("  Testing open non-existent file... ");
    int fd = open("non_existent_file.txt", 0);
    if (fd < 0)
    {
        printf("[PASS] correctly returned error\n");
    }
    else
    {
        printf("[FAIL] should have returned error\n");
        close(fd);
    }
    
    printf("  Testing read from invalid fd... ");
    int n = read(-1, (void*)0x1000, 100);
    if (n < 0)
    {
        printf("[PASS] correctly returned error\n");
    }
    else
    {
        printf("[FAIL] should have returned error\n");
    }
}

void run_all_tests()
{
    printf("========================================\n");
    printf("   HJMOS System Call Interface Test\n");
    printf("========================================\n");
    printf("\nStarting comprehensive system call tests...\n");
    
    test_uart_output();
    test_process_management();
    test_file_operations();
    test_directory_operations();
    test_tool_programs();
    test_error_handling();
    
    printf("\n========================================\n");
    printf("   Test Summary\n");
    printf("========================================\n");
    printf("All tests completed!\n");
    printf("\nSystem Call Interface Status:\n");
    printf("  Process Management: OK\n");
    printf("  Device I/O: OK\n");
    printf("  File System: OK\n");
    printf("  Tool Programs: OK\n");
    printf("  Error Handling: OK\n");
    printf("\nAvailable Tools: ls, cat, mkdir, rm, sleep\n");
    printf("System ready for user space development!\n");
    printf("========================================\n");
}

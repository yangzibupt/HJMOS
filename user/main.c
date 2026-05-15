#include "userlib.h"
#include "userio.h"

extern void run_all_tests();

int main()
{
    printf("========================================\n");
    printf("   HJMOS Init Process\n");
    printf("========================================\n");
    printf("\nStarting system call interface tests...\n");
    
    run_all_tests();
    
    printf("\n========================================\n");
    printf("   System Ready\n");
    printf("========================================\n");
    printf("Init process will keep running...\n");
    
    while (1)
    {
        sleep(10);
    }
}
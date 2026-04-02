#include "kernel/myprintf.h"
#include "kernel/types.h"

int main()
{

    char *s = "11111";

    asm volatile(
        "mv a0, %0\n"
        "li a7, 3\n"
        "ecall\n"
        :
        : "r"(s)
        : "a0", "a7", "memory");

    while (1)
    {
    }
}
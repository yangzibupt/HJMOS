#include "userlib.h"
#include "userio.h"

int main()
{
    char *argv[] = {"shell", 0};
    exec("shell", argv);
    printf("exec shell failed\n");
    exit();
}
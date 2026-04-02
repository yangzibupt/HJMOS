#include "userlib.h"
#include "userio.h"
void printlog()
{

    printf("+=============================================+\n");
    printf("|                                             |\n");
    printf("|    _       _                                |\n");
    printf("|   | |     (_)                               |\n");
    printf("|   | |__    _  _ __ ___    ___   ___         |\n");
    printf("|   | '_ \\  | || '_ ` _ \\  / _ \\ / __|        |\n");
    printf("|   | | | | | || | | | | || (_) |\\__ \\        |\n");
    printf("|   |_| |_| | ||_| |_| |_| \\___/ |___/        |\n");
    printf("|          _/ |                               |\n");
    printf("|         |__/                                |\n");
    printf("|                                             |\n");
    printf("+---------------------------------------------+\n");
    printf("|          Welcome to HJMOS System            |\n");
    printf("+=============================================+\n");
}

int main()
{
    printlog();
    char *argv[8];
    int pid = fork();
    if (pid == 0)
    {
        argv[0] = "shell";
        argv[1] = 0;
        exec("shell", argv);
        exit();
    }
    while (1)
    {
        wait();
    }
}
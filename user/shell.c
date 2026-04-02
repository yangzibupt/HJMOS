#include "userio.h"
#include "userlib.h"
#include "ustring.h"

#define MAX_ARGS 16
#define MAX_INPUT 256

static int readline(char *buf, int max)
{
    int i = 0;
    while (i < max - 1)
    {
        int c = getchar();
        if (c == '\r' || c == '\n')
        {
            putchar('\n');
            break;
        }
        if (c == 8 || c == 127) /* backspace / delete */
        {
            if (i > 0)
            {
                i--;
                putchar(8);
                putchar(' ');
                putchar(8);
            }
            continue;
        }
        putchar(c);
        buf[i++] = (char)c;
    }
    buf[i] = '\0';
    return i;
}

static char *skip_spaces(char *s)
{
    while (*s == ' ' || *s == '\t')
        s++;
    return s;
}
/* 把输入行按空格拆分成 argv 数组，返回 argc */
static int parse(char *line, char **argv, int max_args)
{
    int argc = 0;
    char *p = line;

    while (*p && argc < max_args - 1)
    {
        p = skip_spaces(p);
        if (*p == '\0')
            break;

        argv[argc++] = p;
        while (*p && *p != ' ' && *p != '\t')
            p++;
        if (*p)
        {
            *p = '\0';
            p++;
        }
    }
    argv[argc] = 0;
    return argc;
}

int main()
{
    char line[MAX_INPUT];
    char *argv[MAX_ARGS];
    while (1)
    {
        printf("$ ");
        int len = readline(line, MAX_INPUT);
        if (len == 0)
            continue;
        int argc = parse(line, argv, MAX_ARGS);
        if (argc == 0)
            continue;
        if (strncmp(argv[0], "exit", sizeof("exit")) == 0)
        {
            printf("thanks for using\n");
            exit();
        }
        int pid = fork();
        if (pid < 0)
        {
            printf("shell: fork failed\n");
            continue;
        }
        if (pid == 0)
        {
            int ret = exec(argv[0], argv);
            if (ret < 0)
            {
                printf("shell: exec '%s' failed\n", argv[0]);
                continue;
            }
            exit();
        }
        else
        {
            wait();
            printf("debug\n");
        }
    }

    exit();
}

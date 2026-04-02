#include "userlib.h"
#include "userio.h"
#include <stddef.h>

#define MAX_HISTORY 10
#define MAX_LINE 256
#define MAX_ARGS 16

static int _strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

typedef struct {
    char cmd[MAX_LINE];
} History;

History history[MAX_HISTORY];
int history_count = 0;

void add_history(const char *cmd) {
    if (history_count >= MAX_HISTORY) {
        for (int i = 0; i < MAX_HISTORY - 1; i++) {
            history[i] = history[i + 1];
        }
        history_count = MAX_HISTORY - 1;
    }
    int i;
    for (i = 0; cmd[i] && i < MAX_LINE - 1; i++) {
        history[history_count].cmd[i] = cmd[i];
    }
    history[history_count].cmd[i] = '\0';
    history_count++;
}

void show_history() {
    if (history_count == 0) {
        printf("暂无历史记录\n");
        return;
    }
    for (int i = 0; i < history_count; i++) {
        printf("%d. %s\n", i + 1, history[i].cmd);
    }
}

void clear_history() {
    history_count = 0;
    printf("历史记录已清除\n");
}

void printlog() {
    printf(
        "+=============================================+\n"
        "|                                             |\n"
        "|    _       _                                |\n"
        "|   | |     (_)                               |\n"
        "|   | |__    _  _ __ ___    ___   ___         |\n"
        "|   | '_ \\  | || '_ ` _ \\  / _ \\ / __|        |\n"
        "|   | | | | | || | | | | || (_) |\\__ \\        |\n"
        "|   |_| |_| | ||_| |_| |_| \\___/ |___/        |\n"
        "|          _/ |                               |\n"
        "|         |__/                                |\n"
        "|                                             |\n"
        "+---------------------------------------------+\n"
        "|          Welcome to HJMOS System            |\n"
        "+=============================================+\n");
}

int main() {
    char *argv[MAX_ARGS];
    char line[MAX_LINE];
    
    printlog();
    printf("HJMOS Shell KLing\n");
    printf("Ciallo~~~\n");
    printf("键入help查看帮助信息\n\n");
    while (1) {
        printf("$ ");
        
        int sz = uart_gets_blocking();
        if (sz <= 0 || sz >= MAX_LINE) {
            continue;
        }
        
        for (int i = 0; i < sz; i++) {
            line[i] = ((char *)BUFFER)[i];
        }
        line[sz] = '\0';
        
        if (_strcmp(line, "") == 0) {
            continue;
        }
        
        add_history(line);
        
        int i = 0;
        int argc = 0;
        
        while (line[i]) {
            while (line[i] == ' ' || line[i] == '\t') i++;
            if (line[i] == '\0') break;
            
            argv[argc++] = &line[i];
            
            while (line[i] && line[i] != ' ' && line[i] != '\t') i++;
            
            if (line[i]) {
                line[i++] = '\0';
            }
        }
        
        argv[argc] = NULL;
        
        if (argc == 0) {
            continue;
        }
        
        if (_strcmp(argv[0], "help") == 0) {
            printf("可用命令:\n");
            printf("  help      查看帮助信息\n");
            printf("  history   查看命令历史\n");
            printf("  clear     清除屏幕和历史记录\n");
            printf("  exit      退出shell\n");
            printf("  chat      运行聊天程序\n");
            continue;
        }
        
        if (_strcmp(argv[0], "history") == 0) {
            show_history();
            continue;
        }
        
        if (_strcmp(argv[0], "clear") == 0) {
            clear_history();
            printf("\033[2J\033[H");
            continue;
        }
        
        if (_strcmp(argv[0], "exit") == 0) {
            printf("bye bye\n");
            exit();
        }
        
        if (_strcmp(argv[0], "chat") == 0) {
            if (fork() == 0) {
                exec("chat", argv);
                printf("fail\n");
                exit();
            } else {
                wait();
            }
            continue;
        }  
        printf("error\n");
    }
}

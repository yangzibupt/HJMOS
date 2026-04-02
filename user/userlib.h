#ifndef USERLIB_H
#define USERLIB_H

int exec(const char *path, char **argv);
void exit() __attribute__((noreturn));
int fork(void);
int wait(void);
int uart(int cmd, long arg);

void debug(int c);
#endif
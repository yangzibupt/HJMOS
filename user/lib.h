#ifndef LIB_H
#define LIB_H

int exec(const char *path, char **argv);
void exit() __attribute__((noreturn));
int print(const char *buf);
int fork(void);
int wait(void);

#endif
#ifndef MYPRINTF_H
#define MYPRINTF_H

#include <stdarg.h>
#include "uart.h"
#include "types.h"

int myprintf(const char *fmt, ...);
void panic(const char *msg);

#endif

#ifndef __SPIN_H__
#define __SPIN_H__

#include"types.h"

typedef struct{
    volatile uint32 locked;
}spinlock_t;

#endif
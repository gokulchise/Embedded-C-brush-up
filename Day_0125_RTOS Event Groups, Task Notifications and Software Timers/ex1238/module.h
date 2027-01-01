#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct
{
    unsigned mask;
    bool all,clear;
}
Waiter;
bool wake(unsigned *flags,const Waiter w[3],unsigned *ready);
#endif

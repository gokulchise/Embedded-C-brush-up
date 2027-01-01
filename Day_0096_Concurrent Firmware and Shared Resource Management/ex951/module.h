#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include <threads.h>
#include <limits.h>
typedef struct
{
    atomic_bool held;
} Lock;
bool try_acquire(Lock *l);
void release(Lock *l);
#endif

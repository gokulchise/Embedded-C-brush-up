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
    atomic_uint pending;
    unsigned backlog;
} Work;
void post(Work *w,unsigned mask);
unsigned run(Work *w,unsigned budget,unsigned *handled);
#endif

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
    atomic_uint bits;
} Flags;
void raise_flags(Flags *f,unsigned bits);
unsigned take(Flags *f);
#endif

#ifndef MODULE_H
#define MODULE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>
typedef struct
{
    atomic_uint count;
}
Counter;
void init(Counter *c);
void increment(Counter *c);
unsigned read_count(const Counter *c);
#endif

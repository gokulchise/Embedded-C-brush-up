#include "module.h"
#include <string.h>
void init(Counter *c)
{
    atomic_init(&c->count,0);
}
void increment(Counter *c)
{
    atomic_fetch_add_explicit(&c->count,1,memory_order_relaxed);
}
unsigned read_count(const Counter *c)
{
    return atomic_load_explicit(&c->count,memory_order_relaxed);
}

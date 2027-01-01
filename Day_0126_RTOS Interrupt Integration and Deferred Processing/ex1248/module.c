#include "module.h"
#include <string.h>
#include <limits.h>
void post(Counter *c)
{
    unsigned n=atomic_load_explicit(&c->count,memory_order_relaxed);
    while(n!=UINT_MAX&&!atomic_compare_exchange_weak_explicit(&c->count,&n,n+1U,memory_order_relaxed,memory_order_relaxed))
    {
    }
}
unsigned take(Counter *c)
{
    return atomic_exchange_explicit(&c->count,0,memory_order_relaxed);
}

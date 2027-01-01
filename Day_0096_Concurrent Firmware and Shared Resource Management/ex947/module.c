#include "module.h"
int worker(void *ctx)
{
    Counter *c=ctx;
    for(unsigned i=0;i<10000;i++)atomic_fetch_add_explicit(&c->count,1,memory_order_relaxed);
    return 0;
}

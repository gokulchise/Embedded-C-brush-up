#include "module.h"
int worker(void *ctx)
{
    Counter *c=ctx;
    for(unsigned i=0;i<1000;i++)
    {
        unsigned v=atomic_load(&c->count);
        while(v<255&&!atomic_compare_exchange_weak(&c->count,&v,v+1U))
        {
        }
    }
    return 0;
}

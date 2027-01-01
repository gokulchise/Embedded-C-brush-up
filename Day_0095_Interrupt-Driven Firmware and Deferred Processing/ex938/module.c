#include "module.h"
void signal_event(Counter *c)
{
    unsigned n=atomic_load(&c->n);
    while(n<255U&&!atomic_compare_exchange_weak(&c->n,&n,n+1U))
    {
    }
}
unsigned drain(Counter *c)
{
    return atomic_exchange(&c->n,0);
}

#include "module.h"
void post(Work *w,unsigned mask)
{
    atomic_fetch_or(&w->pending,mask);
}
unsigned run(Work *w,unsigned budget,unsigned *handled)
{
    if(!handled)return 0;
    w->backlog|=atomic_exchange(&w->pending,0);
    *handled=0;
    unsigned n=0;
    while(w->backlog&&n<budget)
    {
        unsigned bit=w->backlog&(~w->backlog+1U);
        w->backlog&=~bit;
        *handled|=bit;
        ++n;
    }
    return n;
}

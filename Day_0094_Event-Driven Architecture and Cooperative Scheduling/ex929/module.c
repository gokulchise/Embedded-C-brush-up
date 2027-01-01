#include "module.h"

bool subscribe(Broker *b,Subscriber s)
{
    if(b->busy || b->n==3 || !s.f) return false;
    b->a[b->n++]=s; return true;
}
bool publish(Broker *b,unsigned event)
{
    if(b->busy || event>=sizeof(unsigned)*CHAR_BIT) return false;
    b->busy=true;
    for(size_t i=0;i<b->n;++i) if(b->a[i].mask&(1U<<event)) b->a[i].f(b->a[i].ctx,event);
    b->busy=false; return true;
}

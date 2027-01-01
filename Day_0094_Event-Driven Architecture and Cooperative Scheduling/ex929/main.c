#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { Broker *b; unsigned calls,last; } Mock;
static void handle(void *ctx,unsigned event) { Mock *m=ctx; ++m->calls; m->last=event; assert(!publish(m->b,event)); assert(!subscribe(m->b,(Subscriber){handle,ctx,1})); }
int main(void)
{
    Broker b={0}; Mock m[3]={{&b,0,0},{&b,0,0},{&b,0,0}};
    for(unsigned i=0;i<3;++i) assert(subscribe(&b,(Subscriber){handle,&m[i],1U<<i}));
    assert(!subscribe(&b,(Subscriber){handle,&m[0],1}));
    for(unsigned i=0;i<3;++i) assert(publish(&b,i));
    for(unsigned i=0;i<3;++i) assert(m[i].calls==1 && m[i].last==i);
    assert(!publish(&b, sizeof(unsigned)*CHAR_BIT));
    puts("Subscriber filtering, capacity and reentry rejection: PASS");
    return 0;
}

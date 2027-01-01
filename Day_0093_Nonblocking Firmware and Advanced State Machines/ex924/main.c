#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { unsigned a[3]; size_t n; } Trace;
static void record(void *ctx,unsigned v) { Trace *t=ctx; assert(t->n<3); t->a[t->n++]=v; }
int main(void)
{
    for(unsigned a=0;a<3;++a) for(unsigned b=0;b<3;++b) {
        Trace t={0}; Machine m={a,record,&t}; assert(change(&m,b)); assert(m.state==b);
        if(a==b) assert(t.n==0); else { assert(t.n==3); assert(t.a[0]==10U+a && t.a[1]==20 && t.a[2]==30U+b); }
        assert(!change(&m,3));
    }
    puts("9 transition traces; invalid target: PASS");
    return 0;
}

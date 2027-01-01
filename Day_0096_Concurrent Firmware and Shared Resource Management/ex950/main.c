#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int writer(void *ctx)
{
    Store *s=ctx;
    for(unsigned i=0;i<20000;i++)write_pair(s,i);
    return 0;
}
int main(void)
{
    Store s;
    assert(init(&s));
    thrd_t t;
    assert(thrd_create(&t,writer,&s)==thrd_success);
    for(unsigned i=0;i<20000;i++)
    {
        Pair p=read_pair(&s);
        assert(p.y==2*p.x);
    }
    assert(thrd_join(t,NULL)==thrd_success);
    assert(read_pair(&s).x==19999);
    destroy(&s);
    puts("20000 concurrent coherent snapshots: PASS");
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
static int writer(void *ctx)
{
    Store *s=ctx;
    for(uint32_t i=1;i<=20000;++i)assert(publish(s,i));
    return 0;
}
static int reader(void *ctx)
{
    Store *s=ctx;
    for(unsigned i=0;i<20000;++i)
    {
        uint32_t v[2];
        assert(read_pair(s,v)&&v[1]==~v[0]);
    }
    return 0;
}
int main(void)
{
    Store s;
    assert(init(&s));
    thrd_t a,b;
    assert(thrd_create(&a,writer,&s)==thrd_success);
    assert(thrd_create(&b,reader,&s)==thrd_success);
    int r;
    assert(thrd_join(a,&r)==thrd_success&&r==0);
    assert(thrd_join(b,&r)==thrd_success&&r==0);
    uint32_t v[2];
    assert(read_pair(&s,v)&&v[0]==20000);
    mtx_destroy(&s.lock);
    puts("20000 concurrent publications and 20000 snapshots: PASS");
    return 0;
}

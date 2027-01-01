#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
typedef struct
{
    Lease lease;
    atomic_uint inside;
}
Shared;
static int worker(void *ctx)
{
    Shared *s=ctx;
    for(unsigned i=0;i<3000;++i)
    {
        uint32_t token;
        while(!acquire(&s->lease,&token))thrd_yield();
        assert(atomic_fetch_add(&s->inside,1)==0);
        assert(!release(&s->lease,token-1));
        assert(atomic_fetch_sub(&s->inside,1)==1);
        assert(release(&s->lease,token));
    }
    return 0;
}
int main(void)
{
    Shared s;
    assert(init(&s.lease));
    atomic_init(&s.inside,0);
    thrd_t t[3];
    for(unsigned i=0;i<3;++i)assert(thrd_create(&t[i],worker,&s)==thrd_success);
    for(unsigned i=0;i<3;++i)
    {
        int r;
        assert(thrd_join(t[i],&r)==thrd_success&&r==0);
    }
    assert(s.lease.gen==9000&&!s.lease.held);
    mtx_destroy(&s.lease.lock);
    puts("9000 concurrent leases; stale releases: PASS");
    return 0;
}

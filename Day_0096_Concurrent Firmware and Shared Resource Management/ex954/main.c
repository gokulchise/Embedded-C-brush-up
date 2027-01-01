#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct
{
    Lease l;
    unsigned value;
} Shared;
static int worker(void *ctx)
{
    Shared *s=ctx;
    for(unsigned i=0;i<5000;i++)
    {
        uint32_t t;
        while(!acquire(&s->l,&t))thrd_yield();
        s->value++;
        assert(!release(&s->l,t-1U));
        assert(release(&s->l,t));
    }
    return 0;
}
int main(void)
{
    Shared s=
    {
        0
    };
    assert(init(&s.l));
    thrd_t t[2];
    for(unsigned i=0;i<2;i++)assert(thrd_create(&t[i],worker,&s)==thrd_success);
    for(unsigned i=0;i<2;i++)assert(thrd_join(t[i],NULL)==thrd_success);
    assert(s.value==10000&&s.l.gen==10000);
    s.l.gen=UINT32_MAX;
    uint32_t tok=0;
    assert(!acquire(&s.l,&tok));
    destroy(&s.l);
    puts("10000 leases; stale-token and exhaustion rejection: PASS");
}

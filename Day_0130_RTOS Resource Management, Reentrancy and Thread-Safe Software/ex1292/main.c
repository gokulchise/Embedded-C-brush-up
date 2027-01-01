#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
typedef struct
{
    Sem sem;
    atomic_uint active;
}
Shared;
static int worker(void *ctx)
{
    Shared *s=ctx;
    for(unsigned i=0;i<5000;++i)
    {
        while(!take(&s->sem))thrd_yield();
        unsigned n=atomic_fetch_add(&s->active,1);
        assert(n<2);
        atomic_fetch_sub(&s->active,1);
        assert(give(&s->sem));
    }
    return 0;
}
int main(void)
{
    Shared s;
    atomic_init(&s.sem.credits,2);
    atomic_init(&s.active,0);
    thrd_t t[4];
    for(unsigned i=0;i<4;++i)assert(thrd_create(&t[i],worker,&s)==thrd_success);
    for(unsigned i=0;i<4;++i)
    {
        int r;
        assert(thrd_join(t[i],&r)==thrd_success&&r==0);
    }
    assert(atomic_load(&s.sem.credits)==2&&atomic_load(&s.active)==0);
    puts("20000 concurrent credit acquisitions: PASS");
    return 0;
}

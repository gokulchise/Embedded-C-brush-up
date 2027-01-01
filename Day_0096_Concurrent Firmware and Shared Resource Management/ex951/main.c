#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct
{
    Lock lock;
    unsigned value;
} Shared;
static int worker(void *ctx)
{
    Shared *s=ctx;
    for(unsigned i=0;i<10000;i++)
    {
        while(!try_acquire(&s->lock))thrd_yield();
        s->value++;
        release(&s->lock);
    }
    return 0;
}
int main(void)
{
    Shared s=
    {
        0
    };
    assert(try_acquire(&s.lock));
    assert(!try_acquire(&s.lock));
    release(&s.lock);
    thrd_t t[2];
    for(unsigned i=0;i<2;i++)assert(thrd_create(&t[i],worker,&s)==thrd_success);
    for(unsigned i=0;i<2;i++)assert(thrd_join(t[i],NULL)==thrd_success);
    assert(s.value==20000);
    puts("20000 protected operations; busy rejection: PASS");
}

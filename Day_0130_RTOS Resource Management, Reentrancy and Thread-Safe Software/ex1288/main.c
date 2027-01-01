#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
static int worker(void *ctx)
{
    Counter *c=ctx;
    for(unsigned i=0;i<10000;++i)increment(c);
    return 0;
}
int main(void)
{
    Counter c;
    init(&c);
    thrd_t t[4];
    for(unsigned i=0;i<4;++i)assert(thrd_create(&t[i],worker,&c)==thrd_success);
    for(unsigned i=0;i<4;++i)
    {
        int r;
        assert(thrd_join(t[i],&r)==thrd_success&&r==0);
    }
    assert(read_count(&c)==40000);
    puts("40000 concurrent increments: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int producer(void *ctx)
{
    Ring *r=ctx;
    for(unsigned i=0;i<100000;i++)
    {
        while(!push(r,(uint16_t)i))thrd_yield();
    }
    return 0;
}
int main(void)
{
    Ring r=
    {
        0
    };
    thrd_t t;
    assert(thrd_create(&t,producer,&r)==thrd_success);
    for(unsigned i=0;i<100000;i++)
    {
        uint16_t x;
        while(!pop(&r,&x))thrd_yield();
        assert(x==(uint16_t)i);
    }
    assert(thrd_join(t,NULL)==thrd_success);
    puts("100000 concurrent FIFO transfers: PASS");
}

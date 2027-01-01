#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int producer(void *ctx)
{
    Mail *m=ctx;
    for(uint32_t i=0;i<10000;i++)while(!send(m,i))thrd_yield();
    return 0;
}
int main(void)
{
    Mail m=
    {
        0
    };
    thrd_t t;
    assert(thrd_create(&t,producer,&m)==thrd_success);
    for(uint32_t i=0;i<10000;i++)
    {
        uint32_t x;
        while(!receive(&m,&x))thrd_yield();
        assert(x==i);
    }
    assert(thrd_join(t,NULL)==thrd_success);
    puts("10000 release/acquire mailbox transfers: PASS");
}

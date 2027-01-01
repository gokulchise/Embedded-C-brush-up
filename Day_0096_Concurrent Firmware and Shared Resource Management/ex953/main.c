#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int producer(void *ctx)
{
    Mail *q=ctx;
    for(unsigned i=0;i<10000;i++)assert(send(q,i));
    close_mail(q);
    return 0;
}
int main(void)
{
    Mail q;
    assert(init(&q));
    thrd_t t;
    assert(thrd_create(&t,producer,&q)==thrd_success);
    for(unsigned i=0;i<10000;i++)
    {
        unsigned v;
        assert(receive(&q,&v)&&v==i);
    }
    unsigned v=99;
    assert(!receive(&q,&v)&&v==99);
    assert(!send(&q,0));
    assert(thrd_join(t,NULL)==thrd_success);
    destroy(&q);
    puts("10000 blocking transfers; close and drain: PASS");
}

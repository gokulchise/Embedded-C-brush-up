#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
typedef struct
{
    Queue *q;
    unsigned id;
}
Arg;
static int producer(void *ctx)
{
    Arg *a=ctx;
    for(unsigned i=0;i<5000;++i)while(!send(a->q,a->id*5000+i))thrd_yield();
    return 0;
}
int main(void)
{
    Queue q;
    assert(init(&q));
    Arg a[2]=
    {
        {
            &q,0
        },
        {
            &q,1
        }
    };
    thrd_t t[2];
    for(unsigned i=0;i<2;++i)assert(thrd_create(&t[i],producer,&a[i])==thrd_success);
    unsigned next[2]=
    {
        0
    };
    for(unsigned i=0;i<10000;++i)
    {
        unsigned v;
        while(!receive(&q,&v))thrd_yield();
        unsigned id=v/5000;
        assert(id<2&&v%5000==next[id]++);
    }
    for(unsigned i=0;i<2;++i)
    {
        int r;
        assert(thrd_join(t[i],&r)==thrd_success&&r==0);
        assert(next[i]==5000);
    }
    assert(q.n==0);
    mtx_destroy(&q.lock);
    puts("10000 concurrent FIFO transfers; per-producer order: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct
{
    Queue *q;
    unsigned source;
} Job;
static int producer(void *ctx)
{
    Job *j=ctx;
    for(unsigned i=0;i<5000;i++)
    {
        Event e=
        {
            j->source,i
        };
        while(!post(j->q,e))thrd_yield();
    }
    return 0;
}
int main(void)
{
    Queue q;
    assert(init(&q));
    Event e=
    {
        0,0
    };
    assert(!post(&q,(Event){2,0}));
    for(unsigned i=0;i<CAP;i++)assert(post(&q,(Event){0,i}));
    assert(!post(&q,e));
    for(unsigned i=0;i<CAP;i++)assert(pop(&q,&e)&&e.seq==i);
    assert(!pop(&q,&e)&&e.seq==CAP-1);
    Job j[2]=
    {
        {
            &q,0
        },
        {
            &q,1
        }
    };
    thrd_t t[2];
    for(unsigned i=0;i<2;i++)assert(thrd_create(&t[i],producer,&j[i])==thrd_success);
    unsigned next[2]=
    {
        0
    };
    for(unsigned i=0;i<10000;i++)
    {
        while(!pop(&q,&e))thrd_yield();
        assert(e.source<2&&e.seq==next[e.source]);
        next[e.source]++;
    }
    for(unsigned i=0;i<2;i++)assert(thrd_join(t[i],NULL)==thrd_success);
    assert(next[0]==5000&&next[1]==5000);
    assert(post(&q,(Event){1,5000}));
    close_queue(&q);
    assert(!post(&q,(Event){0,5000}));
    assert(pop(&q,&e)&&e.source==1&&e.seq==5000);
    assert(!pop(&q,&e));
    destroy(&q);
    puts("10000 concurrent events; full, FIFO, close/drain: PASS");
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct
{
    Bank *b;
    unsigned from;
} Job;
static int worker(void *ctx)
{
    Job *j=ctx;
    for(unsigned i=0;i<10000;i++)transfer(j->b,j->from,1);
    return 0;
}
int main(void)
{
    Bank b;
    assert(init(&b));
    Job j[2]=
    {
        {
            &b,0
        },
        {
            &b,1
        }
    };
    thrd_t t[2];
    for(unsigned i=0;i<2;i++)assert(thrd_create(&t[i],worker,&j[i])==thrd_success);
    for(unsigned i=0;i<2;i++)assert(thrd_join(t[i],NULL)==thrd_success);
    assert(b.balance[0]==10000&&b.balance[1]==10000);
    destroy(&b);
    puts("20000 opposite-direction transfers; balances conserved: PASS");
}

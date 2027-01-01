#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
typedef struct
{
    Resources *r;
    unsigned first;
}
Arg;
static int worker(void *ctx)
{
    Arg *a=ctx;
    for(unsigned i=0;i<10000;++i)assert(use_pair(a->r,a->first,1U-a->first));
    return 0;
}
int main(void)
{
    Resources r=
    {
        .count=0
    };
    for(unsigned i=0;i<2;++i)assert(mtx_init(&r.locks[i],mtx_plain)==thrd_success);
    Arg a[2]=
    {
        {
            &r,0
        },
        {
            &r,1
        }
    };
    thrd_t t[2];
    for(unsigned i=0;i<2;++i)assert(thrd_create(&t[i],worker,&a[i])==thrd_success);
    for(unsigned i=0;i<2;++i)
    {
        int x;
        assert(thrd_join(t[i],&x)==thrd_success&&x==0);
    }
    assert(r.count==20000);
    for(unsigned i=0;i<2;++i)mtx_destroy(&r.locks[i]);
    puts("20000 ordered dual-lock operations: PASS");
    return 0;
}

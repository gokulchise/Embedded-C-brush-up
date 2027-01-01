#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<=32;++a)for(unsigned b=0;b<=32;++b)for(unsigned n=0;n<=33;++n)
    {
        Quota q=
        {
            {
                a,b,0
            },a+b
        };
        bool ok=n&&a+n<=32&&a+b+n<=64;
        assert(take(&q,0,n)==ok);
        assert(q.total==a+b+(ok?n:0));
        if(ok)assert(release(&q,0,n)&&q.total==a+b);
        ++cases;
    }
    printf("%u quota decisions: PASS\n",cases);
    return 0;
}

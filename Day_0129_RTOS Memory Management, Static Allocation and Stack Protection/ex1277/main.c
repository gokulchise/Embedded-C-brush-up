#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    unsigned cases=0;
    for(size_t u=0;u<=128;++u)for(size_t n=1;n<=32;++n)for(size_t al=1;al<=16;al*=2)
    {
        Arena a=
        {
            .used=u
        };
        size_t off=999,r=u;
        while(r%al)++r;
        bool ok=n<=128-r;
        assert(reserve(&a,n,al,&off)==ok);
        assert(off==(ok?r:999)&&a.used==(ok?r+n:u));
        ++cases;
    }
    printf("%u aligned reservations: PASS\n",cases);
    return 0;
}

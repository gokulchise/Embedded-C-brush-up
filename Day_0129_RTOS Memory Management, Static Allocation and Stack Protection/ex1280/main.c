#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    unsigned cases=0;
    for(size_t n=1;n<=64;++n)for(size_t u=0;u<=n;++u)
    {
        uint8_t a[64];
        memset(a,0xA5,n);
        memset(a+u,0,n-u);
        size_t v=99;
        bool low=false;
        assert(inspect(a,n,&v,&low)&&v==u&&low==(u<16));
        ++cases;
    }
    printf("%u stack fill patterns: PASS\n",cases);
    return 0;
}

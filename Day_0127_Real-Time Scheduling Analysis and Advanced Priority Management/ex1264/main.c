#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned n=0;
    for(uint32_t t=1;t<=8;++t)for(uint32_t d=1;d<=t;++d)for(uint32_t c=1;c<=d;++c)for(uint32_t l=0;l<64;++l)
    {
        uint32_t v=99,r=0;
        for(uint32_t e=d;e<=l;e+=t)r+=c;
        assert(demand(l,c,d,t,&v)&&v==r);
        ++n;
    }
    printf("%u demand bound cases: PASS\n",n);
    return 0;
}

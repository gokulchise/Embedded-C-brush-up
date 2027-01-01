#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned n=0;
    for(uint32_t w=1;w<=32;++w)for(uint32_t j=0;j<8;++j)for(uint32_t t=1;t<=8;++t)for(uint32_t c=1;c<=t;++c)
    {
        uint64_t v=0,r=0;
        for(uint32_t a=0;a<w+j;a+=t)r+=c;
        assert(jitter(w,j,t,c,&v)&&v==r);
        ++n;
    }
    printf("%u jitter cases: PASS\n",n);
    return 0;
}

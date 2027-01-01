#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned n=0;
    for(uint32_t p=1;p<=16;++p)for(uint32_t c=1;c<=p;++c)for(uint32_t w=0;w<64;++w)
    {
        uint32_t v=99,ref=0;
        for(uint32_t t=0;t<w;t+=p)ref+=c;
        assert(interference(w,p,c,&v)&&v==ref);
        ++n;
    }
    uint32_t v=99;
    assert(!interference(UINT32_MAX,2,2,&v)&&v==99);
    printf("%u interference cases: PASS\n",n);
    return 0;
}

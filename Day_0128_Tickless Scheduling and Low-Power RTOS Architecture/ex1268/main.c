#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned n=0;
    for(uint32_t t=0;t<64;++t)for(uint32_t a=1;a<=16;++a)for(uint32_t b=1;b<=16;++b)
    {
        uint32_t v=99,r=t*b/a;
        assert(counts(t,a,b,32,&v)==(r>0&&r<=32));
        assert(v==(r>0&&r<=32?r:99U));
        ++n;
    }
    printf("%u timer conversions: PASS\n",n);
    return 0;
}

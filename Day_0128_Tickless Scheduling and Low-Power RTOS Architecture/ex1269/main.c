#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned n=0;
    for(uint32_t a=1;a<=16;++a)for(uint32_t b=1;b<=16;++b)
    {
        Clock c=
        {
            a,b,0
        };
        uint64_t sum=0,total=0;
        for(uint32_t d=0;d<64;++d)
        {
            uint32_t v;
            assert(advance(&c,d,&v));
            sum+=d;
            total+=v;
            assert(total==sum*a/b&&c.rem==sum*a%b);
            ++n;
        }
    }
    Clock c=
    {
        1000,32768,0
    };
    uint32_t v;
    assert(advance(&c,32768,&v)&&v==1000);
    printf("%u fractional clock updates: PASS\n",n);
    return 0;
}

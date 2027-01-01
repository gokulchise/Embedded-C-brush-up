#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    Transfer t=
    {
        0
    };
    for(uint32_t i=1;i<=1000;++i)
    {
        uint32_t k=0;
        assert(begin(&t,&k)&&k==i);
        assert(!begin(&t,&k));
        assert(!complete(&t,k-1));
        assert(!cancel(&t,false)&&t.active);
        if(i%2)assert(cancel(&t,true));
        else assert(complete(&t,k));
        assert(!complete(&t,k));
    }
    t.gen=UINT32_MAX;
    uint32_t k=99;
    assert(!begin(&t,&k)&&k==99);
    puts("1000 DMA token cycles: PASS");
    return 0;
}

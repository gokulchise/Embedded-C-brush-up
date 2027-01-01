#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    uint32_t a,b;
    for(uint32_t rate=1;rate<=20000;rate++)
    {
        assert(timing(rate,&a,&b));
        if(rate<=19200)
        {
            assert((uint64_t)a*rate>=16500000&&((uint64_t)a-1)*rate<16500000);
            assert((uint64_t)b*rate>=38500000&&((uint64_t)b-1)*rate<38500000);
        }
        else assert(a==750&&b==1750);
    }
    assert(timing(9600,&a,&b)&&a==1719&&b==4011);
    puts("20000 timing configurations: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t i=0;i<256;i++)
    {
        Capture c=
        {
            0
        };
        uint32_t d=99;
        assert(!edge(&c,UINT32_MAX-i,&d)&&d==99);
        for(uint32_t j=0;j<256;j++)
        {
            uint32_t t=c.stamp+j;
            assert(edge(&c,t,&d)&&d==j);
        }
    }
    puts("65536 interval checks including rollover: PASS");
}

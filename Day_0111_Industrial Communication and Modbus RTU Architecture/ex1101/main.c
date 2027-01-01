#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned a=0;a<8;a++)for(unsigned v=0;v<256;v++)
    {
        uint16_t m[4]=
        {
            1,2,3,4
        } ;
        assert(write_reg(m,a,(uint16_t)v)==(a<4?0U:2U));
        for(unsigned i=0;i<4;i++)assert(m[i]==(i==a?v:i+1));
    }
    puts("2048 single-register updates: PASS");
    return 0;
}

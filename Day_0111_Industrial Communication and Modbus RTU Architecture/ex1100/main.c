#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    uint16_t m[8]=
    {
        0,1,2,3,4,5,6,7
    } ,o[8];
    for(unsigned a=0;a<10;a++)for(unsigned q=0;q<10;q++)
    {
        for(unsigned i=0;i<8;i++)o[i]=99;
        bool ok=a<8&&q>0&&q<=8-a;
        assert(read_regs(m,a,q,o)==ok);
        for(unsigned i=0;i<8;i++)assert(o[i]==(ok&&i<q?a+i:99));
    }
    puts("100 register windows: PASS");
    return 0;
}

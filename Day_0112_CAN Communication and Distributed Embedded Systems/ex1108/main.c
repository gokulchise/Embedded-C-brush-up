#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    unsigned checks=0;
    for(unsigned id=0;id<2048;id++)for(unsigned m=0;m<16;m++)
    {
        uint16_t mask=(uint16_t)(m<<7);
        bool ok=true;
        for(unsigned b=0;b<11;b++)if((mask&(1U<<b))&&((id^0x320U)&(1U<<b)))ok=false;
        assert(match((uint16_t)id,0x320,mask)==ok);
        checks++;
    }
    assert(!match(2048,0,0));
    printf("%u filter checks: PASS\n",checks);
    return 0;
}

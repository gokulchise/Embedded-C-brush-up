#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(unsigned mask=0;mask<16;mask++)for(unsigned age=0;age<16;age++)
    {
        Nodes n=
        {
            0
        } ;
        uint32_t t=UINT32_MAX-5;
        for(unsigned i=0;i<4;i++)if(mask&(1U<<i))assert(beat(&n,i,t));
        assert(online(&n,t+age)==(age<10?mask:0));
    }
    puts("256 heartbeat configurations: PASS");
    return 0;
}

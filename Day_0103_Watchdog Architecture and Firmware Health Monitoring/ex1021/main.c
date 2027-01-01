#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned s=0;s<16;++s)
        for(uint32_t d=0;d<16;++d)
        {
            Monitor m={0}; unsigned ref=0;
            for(unsigned i=0;i<4;++i)
            {
                if(s&(1U<<i)) assert(mark(&m,i,UINT32_MAX-2U));
                if(!(s&(1U<<i)) || d>=2U*(i+1U)) ref|=1U<<i;
            }
            assert(stale(&m,UINT32_MAX-2U+d)==ref);
        }
    puts("256 freshness snapshots: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    for(uint32_t t=0;t<128;++t)for(unsigned done=0;done<2;++done)
    {
        Job j=
        {
            0
        };
        uint32_t s=UINT32_MAX-2U;
        release(&j,s);
        if(done)finish(&j,s+t);
        else poll(&j,s+t);
        assert(j.misses==(unsigned)(done?t>5:t>=5));
        uint32_t v=j.misses;
        poll(&j,s+t+100U);
        assert(j.misses==(done?v:1U));
    }
    puts("256 deadline monitor cases: PASS");
    return 0;
}

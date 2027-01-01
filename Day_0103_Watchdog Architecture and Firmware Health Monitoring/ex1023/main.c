#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(uint32_t b=0;b<32;++b)
    {
        Stats s={0};
        for(uint32_t d=0;d<64;++d)
        { assert(record(&s,UINT32_MAX-10U,UINT32_MAX-10U+d,b)==(d<=b)); assert(s.max==d); }
        assert(s.overruns==63U-b);
    }
    Stats s={0,UINT32_MAX}; assert(!record(&s,0,2,1)&&s.overruns==UINT32_MAX);
    puts("2048 execution budget checks: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned killed=0;
    for(uint32_t limit=0;limit<64;++limit) for(uint32_t dt=0;dt<128;++dt) {
        uint32_t stamp=UINT32_MAX-10U;
        bool expected=dt<limit;
        assert(fresh(stamp+dt,stamp,limit)==expected);
        if(mutant(stamp+dt,stamp,limit)!=expected) ++killed;
    }
    assert(killed==64);
    puts("8192 freshness cases; mutant detected at 64 boundaries: PASS");
    return 0;
}

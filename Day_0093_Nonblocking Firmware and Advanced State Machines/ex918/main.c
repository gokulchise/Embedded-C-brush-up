#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for (unsigned mask=0; mask<256; ++mask) {
        Debounce d={0}; bool stable=false; unsigned streak=0;
        for (unsigned i=0; i<8; ++i) {
            bool raw=(mask&(1U<<i))!=0; bool old=stable;
            if (raw==stable) streak=0; else if (++streak==4) { stable=raw; streak=0; }
            assert(sample(&d,raw,UINT32_MAX-3U+i)==(old!=stable)); assert(d.stable==stable);
        }
    }
    puts("2048 debounce samples: PASS");
    return 0;
}

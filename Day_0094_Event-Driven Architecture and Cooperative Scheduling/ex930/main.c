#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned start=0;start<4;++start) for(unsigned mask=0;mask<16;++mask) {
        Arbiter a={start}; unsigned seen=0;
        for(unsigned k=0;k<4;++k) { unsigned v=99; assert(select_ready(&a,mask,&v)==(mask!=0)); if(mask) { assert(mask&(1U<<v)); seen|=1U<<v; } else assert(v==99 && a.next==start); }
        assert(seen==mask);
    }
    puts("256 arbiter selections; ready-mask coverage: PASS");
    return 0;
}

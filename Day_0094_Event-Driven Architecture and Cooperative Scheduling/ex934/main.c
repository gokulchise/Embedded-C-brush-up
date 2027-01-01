#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned mask=0;mask<16;++mask) {
        Timers t={0}; uint32_t now=UINT32_MAX-1U;
        for(unsigned i=0;i<4;++i) { assert(arm(&t,i,now,i+1U)); if(!(mask&(1U<<i))) assert(cancel(&t,i)); }
        for(unsigned i=0;i<4;++i) { assert(poll(&t,now+i+1U)==(mask&(1U<<i))); assert(poll(&t,now+i+1U)==0); }
        assert(!t.active); assert(!arm(&t,4,now,1)); assert(!arm(&t,0,now,0));
    }
    puts("64 timer expiration cases; wrap, cancel and one-shot: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for (uint32_t n=1; n<=20; ++n) {
        Button b={0}; uint32_t t=UINT32_MAX-2U; unsigned events=0;
        assert(feed(&b,true,t)==NONE);
        for (uint32_t i=1; i<n; ++i) {
            Event e=feed(&b,true,t+i); assert(e==(i==5?LONG:NONE)); if(e!=NONE) ++events;
        }
        Event e=feed(&b,false,t+n); assert(e==(n<5?SHORT:n==5?LONG:NONE)); if(e!=NONE) ++events;
        assert(events==1); assert(feed(&b,false,t+n+1U)==NONE);
    }
    puts("20 press durations; exactly one event: PASS");
    return 0;
}

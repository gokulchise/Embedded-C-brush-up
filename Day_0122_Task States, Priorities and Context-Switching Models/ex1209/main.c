#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(uint32_t n=1;n<=32;++n) for(uint32_t dt=0;dt<64;++dt) { Task t={0}; uint32_t start=UINT32_MAX-10U; assert(block(&t,start,n)); assert(wake(&t,start+dt)==(dt>=n)); assert(t.state==(dt>=n?READY:BLOCKED)); Task s={SUSPENDED,start,n}; assert(!wake(&s,start+dt)&&!block(&s,start,1)); ++cases; }
    printf("%u delayed wakeups: PASS\n",cases);
    return 0;
}

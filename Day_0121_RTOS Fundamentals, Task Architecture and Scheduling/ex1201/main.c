#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(uint32_t duration=1;duration<=32;++duration) for(uint32_t dt=0;dt<64;++dt) { Delay d={0}; uint32_t now=UINT32_MAX-10U; assert(start(&d,now,duration)); assert(!start(&d,now,1)); assert(poll(&d,now+dt)==(dt>=duration)); assert(d.pending==(dt<duration)); if(dt>=duration) assert(!poll(&d,now+dt)); ++cases; }
    printf("%u delay cases including rollover: PASS\n",cases);
    return 0;
}

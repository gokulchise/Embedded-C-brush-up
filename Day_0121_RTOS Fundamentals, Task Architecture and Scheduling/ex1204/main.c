#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned t1=1;t1<=16;++t1) for(unsigned t2=1;t2<=16;++t2) for(unsigned c1=0;c1<=t1+1;++c1) for(unsigned c2=0;c2<=t2+1;++c2) { bool ref=c1&&c2&&c1<=t1&&c2<=t2&&c1*t2<=t1*(t2-c2); assert(admit((uint16_t)c1,(uint16_t)t1,(uint16_t)c2,(uint16_t)t2)==ref); ++cases; }
    assert(admit(32767,65535,32768,65535)); assert(!admit(65535,65535,1,65535)); printf("%u utilization cases: PASS\n",cases);
    return 0;
}

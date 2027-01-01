#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(uint32_t t=1;t<=256;++t) for(uint32_t b=0;b<=t;++b) {
        uint16_t v=0; assert(utilization(b,t,&v));
        assert(v==(uint16_t)((b*1000U+t/2U)/t));
    }
    uint16_t v=42; assert(!utilization(2,1,&v)&&v==42);
    assert(utilization(UINT32_MAX,UINT32_MAX,&v)&&v==1000);
    puts("33152 utilization cases; full range: PASS");
    return 0;
}

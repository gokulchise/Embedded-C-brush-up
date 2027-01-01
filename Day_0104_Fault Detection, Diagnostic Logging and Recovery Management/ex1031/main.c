#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned id=0;id<4;++id)for(uint32_t d=0;d<32;++d)
    {Limiter l={0};uint32_t t=UINT32_MAX-2U;assert(admit(&l,id,t));assert(admit(&l,id,t+d)==(d>=5));assert(l.suppressed==(d<5?1U:0U));assert(admit(&l,(id+1)%4,t+d));}
    puts("128 rate-limit cases; independent fault channels: PASS");
    return 0;
}

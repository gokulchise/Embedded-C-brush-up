#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned a=0;a<32;++a) for(unsigned b=0;b<32;++b) for(unsigned r=0;r<2;++r) { Config c={0,100,9}; bool ok=a<b && r==1; assert(update(&c,8U+r,(uint16_t)a,(uint16_t)b)==ok); assert(c.low==(ok?a:0) && c.high==(ok?b:100) && c.rev==(ok?10U:9U)); }
    Config c={0,100,UINT32_MAX}; assert(!update(&c,UINT32_MAX,1,2)); puts("2048 configuration attempts; exhaustion: PASS");
    return 0;
}

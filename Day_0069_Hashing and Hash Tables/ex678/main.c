#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static uint32_t mix(uint32_t x)
{
    x^=x>>16;
    x*=UINT32_C(0x7feb352d);
    x^=x>>15;
    x*=UINT32_C(0x846ca68b);
    return x^(x>>16);
}
int main(void)
{
    unsigned raw[8]=
    {
        0
    },mixed[8]=
    {
        0
    };
    for(uint32_t i=0;i<16;++i)
    {
        uint32_t k=i*16U;
        ++raw[k%8U];
        ++mixed[mix(k)%8U];
    }
    unsigned a=0,b=0,total=0;
    for(unsigned i=0;i<8;++i)
    {
        a+=raw[i]?raw[i]-1:0;
        b+=mixed[i]?mixed[i]-1:0;
        total+=mixed[i];
    }
    assert(a==15&&total==16&&b<a);
    printf("Raw collisions=%u; mixed collisions=%u: PASS\n",a,b);
}

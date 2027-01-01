#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    uint32_t rates[]=
    {
        125000,250000,500000,1000000
    } ;
    for(unsigned i=0;i<4;i++)
    {
        Timing t;
        assert(timing(42000000,rates[i],&t));
        assert((uint64_t)rates[i]*t.prescaler*(1+t.bs1+t.bs2)==42000000);
        assert(t.bs1<=16&&t.bs2<=8&&t.prescaler<=1024);
        printf("%u bps: prescaler=%u BS1=%u BS2=%u\n",(unsigned)rates[i],t.prescaler,t.bs1,t.bs2);
    }
    Timing t=
    {
        0
    } ;
    assert(!timing(42000000,123457,&t));
    puts("4 exact rates and impossible rate: PASS");
    return 0;
}

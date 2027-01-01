#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(uint32_t p=1;p<=32;++p) for(uint32_t dt=0;dt<128;++dt) { uint32_t base=UINT32_MAX-50U,a=base,b=base,n=0; while(base+dt-b>=p){b+=p;++n;} assert(releases(&a,base+dt,p)==n&&a==b);++cases; }
    printf("%u periodic release cases: PASS\n",cases);
    return 0;
}

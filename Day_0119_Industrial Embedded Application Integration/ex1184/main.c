#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(unsigned a=0;a<=15;++a) for(unsigned b=0;b<=15;++b) for(unsigned t=1;t<=16;++t) {
        Average s={0}; uint16_t out=0; assert(add(&s,(uint16_t)a,t)&&add(&s,(uint16_t)b,1)&&mean(&s,&out));
        assert(out==(a*t+b+(t+1)/2)/(t+1)); ++cases;
    }
    Average s={.ms=UINT32_MAX}; assert(!add(&s,1,1)); printf("%u weighted averages: PASS\n",cases);
    return 0;
}

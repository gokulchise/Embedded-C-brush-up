#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0;
    for(uint32_t p=1;p<=32;++p) for(uint32_t dt=0;dt<256;++dt) {
        uint32_t start=UINT32_MAX-100U,phase=start,missed=999,ref=start,n=0;
        while((uint32_t)(start+dt-ref)>=p) { ref+=p; ++n; }
        assert(release(start+dt,&phase,p,&missed)==(n!=0)); assert(phase==ref&&missed==(n?n-1:999)); ++cases;
    } printf("%u phase-locked release cases: PASS\n",cases);
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    uint32_t seed=UINT32_C(123456789); unsigned accepted=0;
    for(unsigned i=0;i<50000;++i) {
        uint8_t a[4];
        for(size_t j=0;j<4;++j) { seed=seed*UINT32_C(1664525)+UINT32_C(1013904223); a[j]=(uint8_t)(seed>>24); }
        if(i%10U==0) { a[0]=0xA5; a[1]=1; a[3]=(uint8_t)(0xA4^a[2]); }
        size_t n=i%10U==0?4U:i%5U;
        bool ok=n==4 && a[0]==165 && a[1]==1 && (a[2]^a[3])==164;
        uint8_t v=99;
        assert(decode(a,n,&v)==ok && v==(ok?a[2]:99));
        if(ok) ++accepted;
    }
    assert(accepted>=5000);
    printf("50000 deterministic parser trials; %u accepted: PASS\n",accepted);
    return 0;
}

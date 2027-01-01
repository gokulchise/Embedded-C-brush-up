#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    uint32_t seed=19;
    for(unsigned k=0;k<4096;++k) {
        int16_t a[16],b[16]; size_t n=1U+k%16U;
        for(size_t i=0;i<n;++i) { seed=seed*1664525U+1013904223U; a[i]=(int16_t)((int32_t)(seed>>16)-32768); b[n-1U-i]=a[i]; }
        Stats x,y; assert(stats(a,n,&x)&&stats(b,n,&y));
        assert(x.min==y.min&&x.max==y.max&&x.sum==y.sum);
    }
    puts("4096 permutation checks: PASS");
    return 0;
}

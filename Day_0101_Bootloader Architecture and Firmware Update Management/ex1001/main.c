#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t a[32]; for(unsigned j=0;j<32;++j)a[j]=(uint8_t)j;
    for(size_t n=1;n<=32;++n) for(size_t split=1;split<=n;++split) {
        Image i; assert(begin(&i,n)); assert(append(&i,0,a,split));
        assert(!append(&i,split+1,a,1)); assert(i.used==split);
        if(split<n) assert(append(&i,split,a+split,n-split));
        assert(i.used==n && memcmp(i.data,a,n)==0);
    }
    puts("528 image/chunk splits; gap rejection: PASS");
    return 0;
}

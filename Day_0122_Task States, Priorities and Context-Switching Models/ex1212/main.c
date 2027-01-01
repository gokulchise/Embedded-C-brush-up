#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    unsigned cases=0; uint8_t stack[64];
    for(size_t n=1;n<=64;++n) for(size_t used=0;used<=n;++used) { memset(stack,0xA5,n); memset(stack+n-used,0,used); size_t free=99; assert(watermark(stack,n,&free)&&free==n-used); ++cases; }
    printf("%u stack fill patterns: PASS\n",cases);
    return 0;
}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

static void correlate(const int16_t a[8],int64_t out[8])
{
    for(size_t lag=0;lag<8;++lag){int64_t s=0;for(size_t i=0;i<8-lag;++i)s+=(int64_t)a[i]*a[i+lag];out[lag]=s;}
}
int main(void)
{
    const int16_t a[8]={1,-1,1,-1,1,-1,1,-1};int64_t o[8];correlate(a,o);
    for(size_t i=0;i<8;++i)assert(o[i]==(i%2?-1:1)*(int64_t)(8-i));
    puts("Autocorrelation: 8 -7 6 -5 4 -3 2 -1: PASS");return 0;
}

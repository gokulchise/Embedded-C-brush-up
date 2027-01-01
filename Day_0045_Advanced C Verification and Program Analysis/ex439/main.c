#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%s:%d: FAIL: %s\n",__FILE__,__LINE__,#x); exit(EXIT_FAILURE); } } while (0)

static bool mean(const uint16_t *a,size_t n,uint16_t *out)
{
    if(!a||!out||!n||n>16) return false;
    uint32_t sum=0;
    for(size_t i=0;i<n;++i) sum+=a[i];
    *out=(uint16_t)(sum/n);return true;
}
int main(void)
{
    uint16_t a[16],b[16],c[16],x=0,y=0,z=0;
    for(unsigned trial=0;trial<1000;++trial){
        size_t n=1U+trial%16U;
        for(size_t i=0;i<n;++i){a[i]=(uint16_t)((trial*17U+i*37U)%60000U);c[i]=(uint16_t)(a[i]+100U);}
        for(size_t i=0;i<n;++i)b[i]=a[n-1-i];
        CHECK(mean(a,n,&x)&&mean(b,n,&y)&&mean(c,n,&z));
        CHECK(x==y && z==x+100U);
    }
    uint16_t hi[]={UINT16_MAX,UINT16_MAX};
    CHECK(mean(hi,2,&x)&&x==UINT16_MAX);
    CHECK(!mean(hi,0,&x)&&x==UINT16_MAX);
    puts("1000 arrays; reversal, translation and bounds: PASS");
}

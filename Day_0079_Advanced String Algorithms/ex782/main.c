#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static void zfunc(const uint8_t *a,size_t n,size_t *z)
{
    if(!n)return;
    z[0]=n; size_t l=0,r=0;
    for(size_t i=1;i<n;++i){
        z[i]=0;
        if(i<r) z[i]=z[i-l]<r-i?z[i-l]:r-i;
        while(z[i]<n-i && a[z[i]]==a[i+z[i]])++z[i];
        if(i+z[i]>r){l=i;r=i+z[i];}
    }
}
int main(void)
{
    unsigned cases=0;
    for(unsigned x=0;x<256;++x){uint8_t a[8];size_t z[8];
        for(size_t i=0;i<8;++i)a[i]=(uint8_t)((x>>i)&1U);
        zfunc(a,8,z);
        for(size_t i=0;i<8;++i){size_t k=0;while(k<8-i && a[k]==a[i+k])++k;assert(z[i]==k);++cases;}
    }
    printf("%u Z entries verified.\n",cases);
}

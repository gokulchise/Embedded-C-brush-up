#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static size_t collect(uint32_t mask,uint32_t out[32]){size_t n=0;while(mask){uint32_t b=mask&(UINT32_C(0)-mask);out[n++]=b;mask^=b;}return n;}
int main(void){for(uint32_t m=0;m<65536U;++m){uint32_t a[32],seen=0;size_t n=collect(m,a);for(size_t i=0;i<n;++i){assert(a[i]&&!(a[i]&(a[i]-1U)));if(i)assert(a[i]>a[i-1]);seen|=a[i];}assert(seen==m);}uint32_t a[32];assert(collect(UINT32_C(0x80000000),a)==1&&a[0]==UINT32_C(0x80000000));puts("65536 sparse dispatch masks plus bit 31: PASS");}

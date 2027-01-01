#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Deterministic packet fuzz testing */
static bool decode(const uint8_t *a,size_t n){if(n<2||a[0]>6||n!=(size_t)a[0]+2)return false;uint8_t x=0;for(size_t i=0;i<n-1;i++)x^=a[i];return x==a[n-1];}
static uint32_t rnd(uint32_t *s){*s=*s*UINT32_C(1664525)+UINT32_C(1013904223);return *s;}

int main(void)
{
uint32_t seed=123;unsigned accepted=0;for(unsigned t=0;t<20000;t++){uint8_t a[8];size_t n=rnd(&seed)%9;for(size_t i=0;i<8;i++)a[i]=(uint8_t)(rnd(&seed)>>24);if(t%2==0&&n>=2){a[0]=(uint8_t)(n-2);a[n-1]=0;for(size_t i=0;i<n-1;i++)a[n-1]^=a[i];}uint8_t parity=0;for(size_t i=0;i<n;i++)parity^=a[i];bool ref=n>=2&&a[0]<=6&&(size_t)a[0]+2==n&&parity==0;assert(decode(a,n)==ref);if(ref)++accepted;}printf("20000 generated packets; %u accepted: PASS\n",accepted);
return 0;
}

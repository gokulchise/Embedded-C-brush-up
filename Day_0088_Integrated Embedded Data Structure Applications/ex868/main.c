#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Histogram median of quantized samples */
static bool median(const uint8_t *a,size_t n,uint8_t *out){if(!a||!out||!n||n>8)return false;size_t h[16]={0};for(size_t i=0;i<n;i++){if(a[i]>=16)return false;++h[a[i]];}size_t k=(n-1)/2;for(unsigned i=0;i<16;i++){if(k<h[i]){*out=(uint8_t)i;return true;}k-=h[i];}return false;}

int main(void)
{
for(unsigned m=0;m<6561;m++){unsigned x=m;uint8_t a[8],b[8],v;for(size_t i=0;i<8;i++){a[i]=(uint8_t)(x%3);x/=3;b[i]=a[i];}for(size_t i=1;i<8;i++){uint8_t t=b[i];size_t j=i;while(j&&b[j-1]>t){b[j]=b[j-1];--j;}b[j]=t;}assert(median(a,8,&v)&&v==b[3]);}uint8_t a[]={16},v=99;assert(!median(a,1,&v)&&v==99);puts("6561 median arrays; rollback: PASS");
return 0;
}

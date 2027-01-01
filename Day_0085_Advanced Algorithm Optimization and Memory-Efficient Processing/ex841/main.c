#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Bounded run-length encoding */
static bool rle(const uint8_t *a,size_t n,uint8_t *out,size_t cap,size_t *len){
    if(!a||!out||!len||n>255)return false;
    size_t runs=0;
    for(size_t i=0;i<n;){size_t j=i+1;while(j<n&&a[j]==a[i])++j;++runs;i=j;}
    if(runs>cap/2)return false;
    size_t k=0;
    for(size_t i=0;i<n;){size_t j=i+1;while(j<n&&a[j]==a[i])++j;
        out[k++]=(uint8_t)(j-i);out[k++]=a[i];i=j;}
    *len=k;return true;
}

int main(void)
{
uint8_t a[]={5,5,5,8,8,1},b[12]={0};size_t n=99;
assert(!rle(a,6,b,5,&n)&&n==99&&b[0]==0);
assert(rle(a,6,b,12,&n)&&n==6);
uint8_t expected[]={3,5,2,8,1,1};assert(!memcmp(b,expected,n));
puts("RLE: (3,5) (2,8) (1,1); capacity rollback: PASS");
return 0;
}

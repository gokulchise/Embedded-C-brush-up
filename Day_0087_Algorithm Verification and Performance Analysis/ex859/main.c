#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Permutation preservation oracle */
static bool valid(const uint8_t *a,const uint8_t *b,size_t n){if(n>256)return false;int count[256]={0};for(size_t i=0;i<n;i++){if(i&&b[i-1]>b[i])return false;++count[a[i]];--count[b[i]];}for(size_t i=0;i<256;i++)if(count[i])return false;return true;}

int main(void)
{
uint8_t a[]={2,1,2,0},b[]={0,1,2,2};assert(valid(a,b,4));for(size_t i=0;i<4;i++){uint8_t old=b[i];b[i]=9;assert(!valid(a,b,4));b[i]=old;}b[0]=2;b[3]=0;assert(!valid(a,b,4));puts("Valid permutation and 5 corrupt candidates: PASS");
return 0;
}

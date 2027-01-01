#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Binary search differential testing */
static size_t lower(const int *a,size_t n,int k){
 size_t l=0,r=n;while(l<r){size_t m=l+(r-l)/2;if(a[m]<k)l=m+1;else r=m;}return l;
}

int main(void)
{
unsigned cases=0;int a[8];
for(unsigned mask=0;mask<256;mask++){int v=0;for(size_t i=0;i<8;i++){v+=(int)((mask>>i)&1U);a[i]=v;}
 for(size_t n=0;n<=8;n++)for(int k=-1;k<=9;k++){size_t r=0;while(r<n&&a[r]<k)++r;assert(lower(a,n,k)==r);++cases;}}
printf("%u differential searches: PASS\n",cases);
return 0;
}

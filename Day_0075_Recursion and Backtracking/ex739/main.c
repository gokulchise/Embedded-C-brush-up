#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static size_t search(const int *a,size_t l,size_t r,size_t n,int k){if(l==r)return n;size_t m=l+(r-l)/2;if(a[m]==k)return m;return k<a[m]?search(a,l,m,n,k):search(a,m+1,r,n,k);}
int main(void){int a[64];for(size_t i=0;i<64;++i)a[i]=(int)(2*i);unsigned count=0;for(size_t n=0;n<=64;++n)for(int k=-1;k<=128;++k){size_t e=n;for(size_t i=0;i<n;++i)if(a[i]==k)e=i;assert(search(a,0,n,n,k)==e);++count;}printf("%u searches: PASS\n",count);}


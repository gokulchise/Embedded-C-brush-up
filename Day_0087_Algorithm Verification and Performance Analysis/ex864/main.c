#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Binary-search operation budget */
static size_t probes(size_t n,size_t k){size_t l=0,r=n,c=0;while(l<r){size_t m=l+(r-l)/2;++c;if(m<k)l=m+1;else r=m;}return c;}
static size_t bound(size_t n){size_t c=0;while(n){++c;n/=2;}return c;}

int main(void)
{
unsigned cases=0;for(size_t n=0;n<=256;n++)for(size_t k=0;k<=n;k++){assert(probes(n,k)<=bound(n));++cases;}printf("%u probe budgets; n=256 bound=%zu: PASS\n",cases,bound(256));
return 0;
}

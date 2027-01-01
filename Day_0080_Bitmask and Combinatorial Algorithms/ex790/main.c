#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned next(unsigned x){unsigned low=x&(0U-x),r=x+low;return r|(((r^x)>>2)/low);}
static size_t generate(unsigned n,unsigned k,unsigned out[256]){if(n>8||k>n)return 0;if(!k){out[0]=0;return 1;}size_t count=0;unsigned limit=1U<<n;for(unsigned x=(1U<<k)-1U;x<limit;x=next(x))out[count++]=x;return count;}
static unsigned pop(unsigned x){unsigned n=0;while(x){x&=x-1U;++n;}return n;}
int main(void){unsigned cases=0;for(unsigned n=0;n<=8;++n)for(unsigned k=0;k<=n;++k){unsigned a[256];size_t len=generate(n,k,a),j=0;for(unsigned x=0;x<(1U<<n);++x)if(pop(x)==k){assert(j<len&&a[j]==x);++j;}assert(j==len);++cases;}printf("%u N/K combinations verified.\n",cases);}

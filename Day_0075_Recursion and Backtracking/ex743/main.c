#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned choose(unsigned n,unsigned k){if(!k)return 1;if(k>n)return 0;return choose(n-1,k-1)+choose(n-1,k);}
int main(void){for(unsigned n=0;n<=8;++n)for(unsigned k=0;k<=9;++k){unsigned e=0;for(unsigned m=0;m<(1U<<n);++m){unsigned c=0;for(unsigned i=0;i<n;++i)c+=(m>>i)&1U;if(c==k)++e;}assert(choose(n,k)==e);}printf("Choose(8,3)=%u; 90 cases: PASS\n",choose(8,3));}


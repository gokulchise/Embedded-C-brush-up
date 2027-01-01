/* Exercise 763: Optimal merge cost */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static unsigned take(unsigned *a,size_t *n){size_t k=0;for(size_t i=1;i<*n;++i)if(a[i]<a[k])k=i;unsigned x=a[k];a[k]=a[--*n];return x;}
static unsigned merge_cost(unsigned *a,size_t n){unsigned c=0;while(n>1){unsigned x=take(a,&n);unsigned y=take(a,&n);a[n++]=x+y;c+=x+y;}return c;}
static unsigned oracle(const unsigned *a,size_t n){if(n<2)return 0;unsigned best=UINT_MAX;for(size_t i=0;i<n;++i)for(size_t j=i+1;j<n;++j){unsigned b[5],x=a[i]+a[j];size_t k=0;for(size_t z=0;z<n;++z)if(z!=i&&z!=j)b[k++]=a[z];b[k++]=x;unsigned c=x+oracle(b,k);if(c<best)best=c;}return best;}
int main(void){unsigned a[]={3,8,2,6,4},b[5];memcpy(b,a,sizeof a);unsigned cost=merge_cost(b,5);assert(cost==oracle(a,5));printf("Minimum merge cost=%u; exhaustive merge oracle: PASS\n",cost);return 0;}

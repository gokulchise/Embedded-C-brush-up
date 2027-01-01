/* Exercise 762: Shortest processing time first */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static unsigned total(const unsigned *a,size_t n){unsigned t=0,s=0;for(size_t i=0;i<n;++i){t+=a[i];s+=t;}return s;}
static void sort(unsigned *a,size_t n){for(size_t i=1;i<n;++i){unsigned x=a[i];size_t j=i;while(j&&a[j-1]>x){a[j]=a[j-1];--j;}a[j]=x;}}
int main(void){unsigned a[]={7,2,4},b[3];memcpy(b,a,sizeof a);sort(b,3);unsigned best=total(b,3);for(size_t i=0;i<3;++i)for(size_t j=0;j<3;++j)if(i!=j){unsigned p[]={a[i],a[j],a[3-i-j]};assert(best<=total(p,3));}printf("Minimum total completion time=%u; six permutations: PASS\n",best);return 0;}

/* Exercise 760: Greedy denomination counterexample */
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static unsigned greedy(unsigned t){unsigned a[]={4,3,1},n=0;for(size_t i=0;i<3;++i){n+=t/a[i];t%=a[i];}return n;}
static unsigned optimal(unsigned t){unsigned dp[33]={0};const unsigned a[]={1,3,4};assert(t<=32);for(unsigned i=1;i<=t;++i){dp[i]=i;for(size_t k=0;k<3;++k)if(a[k]<=i&&dp[i-a[k]]+1<dp[i])dp[i]=dp[i-a[k]]+1;}return dp[t];}
int main(void){assert(greedy(6)==3&&optimal(6)==2);for(unsigned t=0;t<=32;++t)assert(greedy(t)>=optimal(t));puts("Target 6: greedy=3 optimal=2; 33 comparisons: PASS");return 0;}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned lis(const int *a,unsigned n){unsigned dp[6],best=0;for(unsigned i=0;i<n;++i){dp[i]=1;for(unsigned j=0;j<i;++j)if(a[j]<a[i]&&dp[j]+1>dp[i])dp[i]=dp[j]+1;if(dp[i]>best)best=dp[i];}return best;}
int main(void){for(unsigned m=0;m<729;++m){int a[6];unsigned x=m;for(unsigned i=0;i<6;++i){a[i]=(int)(x%3);x/=3;}unsigned best=0;for(unsigned k=0;k<64;++k){int prev=-1;unsigned count=0;bool ok=true;for(unsigned i=0;i<6;++i)if(k&(1U<<i)){if(a[i]<=prev)ok=false;prev=a[i];++count;}if(ok&&count>best)best=count;}assert(lis(a,6)==best);}puts("729 arrays compared with all subsequences: PASS");}


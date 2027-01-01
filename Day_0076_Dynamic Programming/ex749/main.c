#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned mincoins(unsigned t){unsigned dp[65]={0};const unsigned coins[]={1,3,4};for(unsigned i=1;i<=t;++i){dp[i]=i;for(unsigned j=0;j<3;++j)if(coins[j]<=i&&dp[i-coins[j]]+1<dp[i])dp[i]=dp[i-coins[j]]+1;}return dp[t];}
int main(void){for(unsigned t=0;t<=64;++t){unsigned best=t;for(unsigned a=0;3*a<=t;++a)for(unsigned b=0;3*a+4*b<=t;++b){unsigned count=a+b+t-3*a-4*b;if(count<best)best=count;}assert(mincoins(t)==best);}printf("Target 6: %u tokens; 65 cases: PASS\n",mincoins(6));}


#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static bool reachable(const unsigned *a,unsigned n,unsigned t){bool dp[65]={true};for(unsigned i=0;i<n;++i)for(unsigned s=t+1;s-- > a[i];)dp[s]=dp[s]||dp[s-a[i]];return dp[t];}
int main(void){const unsigned a[]={3,5,7,11,13,17};for(unsigned t=0;t<=64;++t){bool expected=false;for(unsigned m=0;m<64;++m){unsigned s=0;for(unsigned i=0;i<6;++i)if(m&(1U<<i))s+=a[i];if(s==t)expected=true;}assert(reachable(a,6,t)==expected);}puts("65 subset targets; exhaustive oracle: PASS");}


#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

static unsigned optimize(const unsigned *w,const unsigned *v,unsigned n,unsigned budget){unsigned dp[21]={0};for(unsigned i=0;i<n;++i)for(unsigned b=budget+1;b-- > w[i];){unsigned candidate=dp[b-w[i]]+v[i];if(candidate>dp[b])dp[b]=candidate;}return dp[budget];}
int main(void){const unsigned w[]={2,3,5,7,8,9},v[]={3,5,9,10,12,13};for(unsigned b=0;b<=20;++b){unsigned best=0;for(unsigned m=0;m<64;++m){unsigned x=0,y=0;for(unsigned i=0;i<6;++i)if(m&(1U<<i)){x+=w[i];y+=v[i];}if(x<=b&&y>best)best=y;}assert(optimize(w,v,6,b)==best);}printf("Budget 20: value=%u; 21 budgets: PASS\n",optimize(w,v,6,20));}


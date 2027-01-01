#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum { N=6, B=20 };
typedef struct{unsigned mask,value,cost;} Plan;
static const unsigned weight[N]={2,3,5,7,8,9},benefit[N]={3,5,9,10,12,13};
static bool plan(unsigned budget,Plan *out){if(budget>B||!out)return false;unsigned dp[N+1][B+1]={0};for(unsigned i=1;i<=N;++i)for(unsigned b=0;b<=budget;++b){dp[i][b]=dp[i-1][b];if(weight[i-1]<=b){unsigned v=dp[i-1][b-weight[i-1]]+benefit[i-1];if(v>dp[i][b])dp[i][b]=v;}}Plan p={0,dp[N][budget],0};unsigned b=budget;for(unsigned i=N;i>0;--i)if(dp[i][b]!=dp[i-1][b]){p.mask|=1U<<(i-1);p.cost+=weight[i-1];b-=weight[i-1];}*out=p;return true;}
int main(void){for(unsigned b=0;b<=B;++b){Plan p;assert(plan(b,&p));unsigned best=0;for(unsigned m=0;m<(1U<<N);++m){unsigned w=0,v=0;for(unsigned i=0;i<N;++i)if(m&(1U<<i)){w+=weight[i];v+=benefit[i];}if(w<=b&&v>best)best=v;}unsigned w=0,v=0;for(unsigned i=0;i<N;++i)if(p.mask&(1U<<i)){w+=weight[i];v+=benefit[i];}assert(p.mask<(1U<<N)&&w==p.cost&&w<=b&&v==p.value&&v==best);}Plan p;assert(plan(12,&p));printf("Budget 12: selected mask=0x%02X cost=%u benefit=%u\n",p.mask,p.cost,p.value);Plan old=p;assert(!plan(21,&p)&&p.mask==old.mask&&p.cost==old.cost&&p.value==old.value);puts("21 budgets; 1344 reference subsets; rollback: PASS");}


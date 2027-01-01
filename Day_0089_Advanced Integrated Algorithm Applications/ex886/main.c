#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Weighted diagnostic window planner */
typedef struct{unsigned s,e,v;} Job;
typedef struct{unsigned value,mask;} Plan;
static bool plan(const Job *a,size_t n,Plan *out){if(!out||(!a&&n)||n>4)return false;Plan dp[5]={{0,0}};for(size_t i=0;i<n;i++){if(a[i].s>=a[i].e||a[i].v>100||(i&&a[i-1].e>a[i].e))return false;size_t j=i;while(j&&a[j-1].e>a[i].s)--j;Plan p={dp[j].value+a[i].v,dp[j].mask|(1U<<(unsigned)i)};dp[i+1]=p.value>dp[i].value?p:dp[i];}*out=dp[n];return true;}

int main(void)
{
Job a[]={{0,2,1},{1,3,1},{2,4,1},{3,5,1}};for(unsigned m=0;m<256;m++){unsigned x=m;for(size_t i=0;i<4;i++){a[i].v=x%4;x/=4;}Plan p;assert(plan(a,4,&p));unsigned best=0;for(unsigned s=0;s<16;s++){unsigned end=0,v=0;bool ok=true;for(size_t i=0;i<4;i++)if(s&(1U<<i)){if(a[i].s<end)ok=false;end=a[i].e;v+=a[i].v;}if(ok&&v>best)best=v;if(s==p.mask)assert(ok&&v==p.value);}assert(p.value==best);}Plan p={99,99};a[1].e=0;assert(!plan(a,4,&p)&&p.value==99&&p.mask==99);puts("256 plans; 4096 reference subsets; rollback: PASS");
return 0;
}

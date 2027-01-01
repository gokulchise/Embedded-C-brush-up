#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

enum{N=6,STATES=16};
typedef struct{unsigned cost,mask;} Plan;
static bool plan(const unsigned cover[N],const unsigned cost[N],unsigned required,Plan *out)
{
    if(!out||required>=STATES)return false;
    for(unsigned i=0;i<N;++i)if(cover[i]>=STATES||!cost[i]||cost[i]>100U)return false;
    Plan d[STATES],next[STATES];
    for(unsigned m=0;m<STATES;++m) { d[m]=(Plan){UINT_MAX,0}; }
    d[0]=(Plan){0,0};
    for(unsigned i=0;i<N;++i){memcpy(next,d,sizeof d);
        for(unsigned m=0;m<STATES;++m)if(d[m].cost!=UINT_MAX){unsigned r=m|cover[i];Plan p={d[m].cost+cost[i],d[m].mask|(1U<<i)};if(p.cost<next[r].cost||(p.cost==next[r].cost&&p.mask<next[r].mask))next[r]=p;}
        memcpy(d,next,sizeof d);}
    Plan best={UINT_MAX,0};for(unsigned m=0;m<STATES;++m)if((m&required)==required&&(d[m].cost<best.cost||(d[m].cost==best.cost&&d[m].mask<best.mask)))best=d[m];
    if(best.cost==UINT_MAX)return false;
    *out=best;return true;
}
static Plan oracle(const unsigned c[N],const unsigned w[N],unsigned required)
{
    Plan best={UINT_MAX,0};for(unsigned s=0;s<(1U<<N);++s){unsigned bits=0,sum=0;for(unsigned i=0;i<N;++i)if(s&(1U<<i)){bits|=c[i];sum+=w[i];}if((bits&required)==required&&sum<best.cost)best=(Plan){sum,s};}return best;
}
int main(void)
{
    const unsigned c[N]={1,2,4,8,3,12},w[N]={3,4,2,5,5,6};
    Plan p;assert(plan(c,w,15,&p));printf("All fault classes: cost=%u ticks, mask=0x%02X\n",p.cost,p.mask);
    unsigned checks=0;
    for(unsigned seed=0;seed<256;++seed){unsigned a[N],b[N];for(unsigned i=0;i<N;++i){a[i]=(seed*(i+3U)+i*7U)%16U;b[i]=1U+(seed+i*11U)%9U;}
        for(unsigned r=0;r<STATES;++r){Plan ref=oracle(a,b,r);p=(Plan){999,99};bool ok=plan(a,b,r,&p);assert(ok==(ref.cost!=UINT_MAX));if(ok)assert(p.cost==ref.cost&&p.mask==ref.mask);else assert(p.cost==999&&p.mask==99);++checks;}}
    p=(Plan){999,99};assert(!plan(c,w,16,&p)&&p.cost==999&&p.mask==99);
    printf("%u plans; %u reference subsets; rollback: PASS\n",checks,checks*64U);
}

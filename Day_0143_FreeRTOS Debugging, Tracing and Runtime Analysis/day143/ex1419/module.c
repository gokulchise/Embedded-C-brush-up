#include "module.h"
#include "demo.h"

typedef struct {uint32_t min,max,n;uint64_t sum;} Stats;
static bool observe(Stats *s,uint32_t begin,uint32_t end){uint32_t d=end-begin;if(d>100000||s->n==UINT32_MAX)return false;if(!s->n||d<s->min)s->min=d;if(d>s->max)s->max=d;++s->n;s->sum+=d;return true;}

void run_demo(void)
{
Stats s={0};uint64_t sum=0;uint32_t lo=UINT32_MAX,hi=0;
for(unsigned i=0;i<10000;++i){uint32_t d=i*7919U%100001U,b=UINT32_MAX-i%100;CHECK(observe(&s,b,b+d));sum+=d;if(d<lo)lo=d;if(d>hi)hi=d;CHECK(s.min==lo&&s.max==hi&&s.n==i+1&&s.sum==sum);}CHECK(!observe(&s,0,100001)&&s.n==10000);puts("10000 latency samples; rollover: PASS");
}

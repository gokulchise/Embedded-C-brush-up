#include "module.h"
#include "demo.h"

typedef struct {uint32_t max,miss;uint64_t sum;} Profile;
static void record(Profile *p,uint32_t begin,uint32_t end,uint32_t budget){
 uint32_t d=end-begin;if(d>p->max)p->max=d;
 p->sum=d>UINT64_MAX-p->sum?UINT64_MAX:p->sum+d;
 if(d>budget&&p->miss<UINT32_MAX)++p->miss;
}

void run_demo(void)
{
Profile p={0};uint64_t sum=0;unsigned max=0,miss=0;
for(unsigned i=0;i<10000;++i){uint32_t d=(i*37U)%1000U;uint32_t begin=UINT32_MAX-i%32;record(&p,begin,begin+d,500);sum+=d;if(d>max)max=d;if(d>500)++miss;CHECK(p.sum==sum&&p.max==max&&p.miss==miss);}
p.sum=UINT64_MAX-1;p.miss=UINT32_MAX;record(&p,0,2,0);CHECK(p.sum==UINT64_MAX&&p.miss==UINT32_MAX);puts("10000 cycle samples; saturation: PASS");
}

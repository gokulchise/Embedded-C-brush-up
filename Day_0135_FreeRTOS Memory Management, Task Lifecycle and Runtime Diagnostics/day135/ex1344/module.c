#include "module.h"
#include "demo.h"

typedef struct{uint32_t n,max;uint64_t sum;} Stats;
static bool record(Stats *s,uint32_t due,uint32_t actual)
{
    uint32_t d=actual-due;
    if(!s||d>INT32_MAX||s->n==UINT32_MAX||d>UINT64_MAX-s->sum)return false;
    ++s->n;s->sum+=d;if(d>s->max)s->max=d;return true;
}
void run_demo(void)
{
    Stats s={0};uint64_t sum=0;
    for(uint32_t i=0;i<10000;++i){uint32_t d=i%101;CHECK(record(&s,UINT32_MAX-50,UINT32_MAX-50+d));sum+=d;CHECK(s.n==i+1&&s.sum==sum&&s.max==(i<100?i:100));}
    CHECK(!record(&s,10,9)&&s.sum==sum);puts("10000 latency samples; rollback: PASS");
}

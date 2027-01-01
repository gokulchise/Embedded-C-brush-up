#include "module.h"
#include "demo.h"

typedef struct {unsigned active;uint32_t stamp;uint64_t total[4];} Run;
static bool switch_to(Run *r,unsigned next,uint32_t now){if(next>3||r->active>3)return false;uint32_t d=now-r->stamp;uint64_t *v=&r->total[r->active];*v=d>UINT64_MAX-*v?UINT64_MAX:*v+d;r->active=next;r->stamp=now;return true;}

void run_demo(void)
{
Run r={.active=3,.stamp=UINT32_MAX-10};uint64_t ref[4]={0};uint32_t now=r.stamp;unsigned old=3;for(unsigned i=0;i<10000;++i){unsigned next=i%4,d=i%23;now+=d;ref[old]+=d;CHECK(switch_to(&r,next,now));CHECK(!memcmp(ref,r.total,sizeof ref));old=next;}CHECK(!switch_to(&r,4,now));r.total[r.active]=UINT64_MAX-1;CHECK(switch_to(&r,0,now+3)&&r.total[old]==UINT64_MAX);puts("10000 task residency intervals: PASS");
}

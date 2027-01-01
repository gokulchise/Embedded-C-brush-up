#include "module.h"
#include "demo.h"

typedef struct {uint32_t worst,missed;} Metrics;
static void observe(Metrics *m,uint32_t scheduled,uint32_t actual,uint32_t deadline)
{
    uint32_t late=actual-scheduled;if(late>m->worst)m->worst=late;if(late>=deadline&&m->missed<UINT32_MAX)++m->missed;
}
void run_demo(void){unsigned n=0;for(unsigned d=1;d<=64;++d)for(unsigned a=0;a<256;++a){Metrics m={0};uint32_t t=UINT32_MAX-10;observe(&m,t,t+a,d);CHECK(m.worst==a&&m.missed==(a>=d?1U:0U));++n;}Metrics m={0,UINT32_MAX};observe(&m,0,10,5);CHECK(m.missed==UINT32_MAX);printf("%u release latency checks: PASS\n",n);}

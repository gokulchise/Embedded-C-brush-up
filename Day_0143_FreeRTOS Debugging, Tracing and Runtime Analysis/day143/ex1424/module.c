#include "module.h"
#include "demo.h"

static unsigned drain(QueueHandle_t q,unsigned budget,uint32_t *sum){uint32_t v;unsigned n=0;while(n<budget&&xQueueReceive(q,&v,0)==pdPASS){*sum+=v;++n;}return n;}

void run_demo(void)
{
static StaticQueue_t cb;static uint8_t buf[4*sizeof(uint32_t)];unsigned n=0;for(unsigned used=0;used<=4;++used)for(unsigned budget=0;budget<16;++budget){QueueHandle_t q=xQueueCreateStatic(4,sizeof(uint32_t),buf,&cb);CHECK(q);for(uint32_t i=1;i<=used;++i)CHECK(xQueueSend(q,&i,0)==pdPASS);uint32_t sum=0;unsigned k=used<budget?used:budget;CHECK(drain(q,budget,&sum)==k);CHECK(sum==k*(k+1)/2&&uxQueueMessagesWaiting(q)==used-k);++n;}printf("%u trace drain configurations: PASS\n",n);
}

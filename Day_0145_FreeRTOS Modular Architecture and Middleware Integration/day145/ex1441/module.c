#include "module.h"
#include "demo.h"

typedef struct {unsigned accepted,failed;} Delivery;
static Delivery publish(QueueHandle_t q[3],unsigned mask,uint16_t v){Delivery d={0};for(unsigned i=0;i<3;++i){unsigned bit=1U<<i;if(mask&bit){if(xQueueSend(q[i],&v,0)==pdPASS)d.accepted|=bit;else d.failed|=bit;}}return d;}

void run_demo(void)
{
static StaticQueue_t cb[3];static uint8_t buf[3][sizeof(uint16_t)];unsigned n=0;for(unsigned mask=0;mask<8;++mask)for(unsigned full=0;full<8;++full)for(unsigned v=0;v<32;++v){QueueHandle_t q[3];uint16_t old=999;for(unsigned i=0;i<3;++i){q[i]=xQueueCreateStatic(1,sizeof old,buf[i],&cb[i]);CHECK(q[i]);if(full&(1U<<i))CHECK(xQueueSend(q[i],&old,0)==pdPASS);}Delivery d=publish(q,mask,(uint16_t)v);CHECK(d.accepted==(mask&~full)&&d.failed==(mask&full));for(unsigned i=0;i<3;++i){uint16_t out=777;CHECK(xQueueReceive(q[i],&out,0)==(((mask|full)&(1U<<i))?pdPASS:pdFAIL));CHECK(out==((full&(1U<<i))?999:(mask&(1U<<i))?v:777));}++n;}printf("%u fanout configurations: PASS\n",n);
}

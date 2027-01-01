#include "module.h"
#include "demo.h"

typedef struct {QueueHandle_t q;bool loss;} Channel;
static bool post(Channel *c,uint32_t v){if(c->loss)return false;if(xQueueSend(c->q,&v,0)!=pdPASS){c->loss=true;return false;}return true;}
static bool recover(Channel *c,bool quiet){if(!c->loss||!quiet)return false;uint32_t v;while(xQueueReceive(c->q,&v,0)==pdPASS){}c->loss=false;return true;}

void run_demo(void)
{
static StaticQueue_t cb;static uint8_t buf[4*sizeof(uint32_t)];for(unsigned i=0;i<1000;++i){Channel c={xQueueCreateStatic(4,sizeof(uint32_t),buf,&cb),false};CHECK(c.q);for(unsigned j=0;j<4;++j)CHECK(post(&c,j));CHECK(!post(&c,5)&&c.loss);CHECK(!recover(&c,false));uint32_t v;CHECK(xQueueReceive(c.q,&v,0)==pdPASS&&v==0);CHECK(!post(&c,9));CHECK(recover(&c,true)&&!c.loss&&uxQueueMessagesWaiting(c.q)==0);CHECK(post(&c,99));}puts("1000 queue loss recovery cycles: PASS");
}

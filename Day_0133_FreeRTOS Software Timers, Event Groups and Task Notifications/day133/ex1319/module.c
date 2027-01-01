#include "module.h"
#include "demo.h"
#include "timers.h"

typedef struct {QueueHandle_t q; uint16_t id;} Context;
static StaticTimer_t cb[2]; static StaticQueue_t qb;
static uint8_t storage[2*sizeof(uint16_t)]; static Context ctx[2];
static void expired(TimerHandle_t t)
{
    Context *c=pvTimerGetTimerID(t);
    CHECK(xQueueSend(c->q,&c->id,0)==pdPASS);
}
void run_demo(void)
{
    QueueHandle_t q=xQueueCreateStatic(2,sizeof(uint16_t),storage,&qb);
    CHECK(q);
    for(unsigned i=0;i<2;++i){
        ctx[i]=(Context){q,(uint16_t)(i+10)};
        TimerHandle_t t=xTimerCreateStatic("id",(TickType_t)(5+i),pdFALSE,&ctx[i],expired,&cb[i]);
        CHECK(t && xTimerStart(t,0)==pdPASS);
    }
    unsigned seen=0;
    for(unsigned i=0;i<2;++i){uint16_t v=0; CHECK(xQueueReceive(q,&v,100)==pdPASS); CHECK(v==10||v==11); seen|=1U<<(v-10U);}
    CHECK(seen==3); puts("Both timer contexts delivered");
}

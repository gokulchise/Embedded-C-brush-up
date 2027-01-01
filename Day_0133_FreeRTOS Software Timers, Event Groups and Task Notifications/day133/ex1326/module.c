#include "module.h"
#include "demo.h"
#include "timers.h"

static StaticTimer_t cb;static StaticQueue_t qb;
static uint8_t storage[4];static QueueHandle_t q;
static void trigger(TimerHandle_t t)
{
    (void)t;uint8_t event=1;
    CHECK(xQueueSend(q,&event,0)==pdPASS);
}
void run_demo(void)
{
    q=xQueueCreateStatic(4,1,storage,&qb);CHECK(q);
    TimerHandle_t t=xTimerCreateStatic("adc",10,pdTRUE,NULL,trigger,&cb);
    CHECK(t && xTimerStart(t,0)==pdPASS);
    for(unsigned i=0;i<5;++i){
        uint8_t event=0;CHECK(xQueueReceive(q,&event,200)==pdPASS && event==1);
        uint16_t raw=(uint16_t)(1000U+100U*i);
        printf("sample %u: %u\n",i,(unsigned)raw);
    }
    CHECK(xTimerStop(t,0)==pdPASS);
}

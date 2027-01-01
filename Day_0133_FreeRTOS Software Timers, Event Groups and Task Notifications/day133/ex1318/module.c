#include "module.h"
#include "demo.h"
#include "timers.h"

static StaticTimer_t cb;
static void expired(TimerHandle_t t)
{
    CHECK(xTaskNotifyGive(pvTimerGetTimerID(t))==pdPASS);
}
void run_demo(void)
{
    TimerHandle_t t=xTimerCreateStatic("periodic",5,pdTRUE,xTaskGetCurrentTaskHandle(),expired,&cb);
    CHECK(t && xTimerStart(t,0)==pdPASS);
    for(unsigned i=0;i<3;++i) CHECK(ulTaskNotifyTake(pdFALSE,100)>0);
    CHECK(xTimerStop(t,0)==pdPASS);
    puts("At least three periodic expirations");
}

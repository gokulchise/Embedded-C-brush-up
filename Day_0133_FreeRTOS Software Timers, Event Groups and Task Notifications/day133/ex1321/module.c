#include "module.h"
#include "demo.h"
#include "timers.h"

static StaticTimer_t cb;
static void expired(TimerHandle_t t){CHECK(xTaskNotifyGive(pvTimerGetTimerID(t))==pdPASS);}
void run_demo(void)
{
    TimerHandle_t t=xTimerCreateStatic("change",100,pdFALSE,xTaskGetCurrentTaskHandle(),expired,&cb);
    CHECK(t && xTimerChangePeriod(t,5,0)==pdPASS);
    CHECK(ulTaskNotifyTake(pdTRUE,50)==1);
    puts("Changed timer period; expiry delivered");
}

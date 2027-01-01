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
    TimerHandle_t t=xTimerCreateStatic("idle",100,pdFALSE,xTaskGetCurrentTaskHandle(),expired,&cb);
    CHECK(t && xTimerStart(t,0)==pdPASS);
    vTaskDelay(20);
    CHECK(xTimerReset(t,0)==pdPASS);
    CHECK(ulTaskNotifyTake(pdTRUE,40)==0);
    CHECK(ulTaskNotifyTake(pdTRUE,200)==1);
    puts("Retriggered timeout expired");
}

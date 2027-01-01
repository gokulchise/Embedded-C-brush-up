#include "module.h"
#include "demo.h"
#include "timers.h"

static StaticTimer_t cb;
static void expired(TimerHandle_t t)
{
    TaskHandle_t owner=pvTimerGetTimerID(t);
    CHECK(xTaskNotifyGive(owner)==pdPASS);
}
void run_demo(void)
{
    TimerHandle_t t=xTimerCreateStatic("once",5,pdFALSE,xTaskGetCurrentTaskHandle(),expired,&cb);
    CHECK(t && xTimerStart(t,0)==pdPASS);
    CHECK(ulTaskNotifyTake(pdTRUE,100)==1);
    CHECK(ulTaskNotifyTake(pdTRUE,20)==0);
    puts("One-shot: one expiry");
}

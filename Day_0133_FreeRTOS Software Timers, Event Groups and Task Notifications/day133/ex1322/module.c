#include "module.h"
#include "demo.h"
#include "timers.h"

static StaticTimer_t cb;
static void expired(TimerHandle_t t){(void)t;}
static void fence(void *arg,uint32_t value){(void)value;CHECK(xTaskNotifyGive(arg)==pdPASS);}
void run_demo(void)
{
    TimerHandle_t t=xTimerCreateStatic("fence",100,pdFALSE,NULL,expired,&cb);
    CHECK(t && xTimerStart(t,0)==pdPASS);
    CHECK(xTimerStop(t,0)==pdPASS);
    CHECK(xTimerDelete(t,0)==pdPASS);
    CHECK(xTimerPendFunctionCall(fence,xTaskGetCurrentTaskHandle(),0,0)==pdPASS);
    CHECK(ulTaskNotifyTake(pdTRUE,100)==1);
    puts("Timer command fence executed");
}

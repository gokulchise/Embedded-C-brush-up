#include "module.h"
#include "demo.h"

static StaticEventGroup_t gb; static EventGroupHandle_t g;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];
static void participant(void *arg)
{
    TaskHandle_t owner=arg;
    EventBits_t b=xEventGroupSync(g,2,3,1000);
    CHECK((b&3U)==3U);
    CHECK(xTaskNotifyGive(owner)==pdPASS);
    vTaskSuspend(NULL);for(;;)vTaskDelay(100);
}
void run_demo(void)
{
    g=xEventGroupCreateStatic(&gb);CHECK(g);
    CHECK(xTaskCreateStatic(participant,"barrier",DEMO_STACK,xTaskGetCurrentTaskHandle(),1,stack,&tcb));
    CHECK((xEventGroupSync(g,1,3,1000)&3U)==3U);
    CHECK(ulTaskNotifyTake(pdTRUE,1000)==1);
    puts("Both participants reached barrier");
}

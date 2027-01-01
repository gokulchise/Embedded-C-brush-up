#include "module.h"
#include "demo.h"

static StaticTask_t tcb;
static StackType_t stack[DEMO_STACK];
static void worker(void *arg)
{
    (void)arg;
    for (;;) vTaskDelay(100);
}
static TaskHandle_t create_worker(void)
{
    TaskHandle_t h=xTaskCreateStatic(worker,"worker",DEMO_STACK,NULL,1,stack,&tcb);
    CHECK(h!=NULL);
    return h;
}

void run_demo(void)
{
    TaskHandle_t h=create_worker();
    vTaskSuspend(h);
    CHECK(eTaskGetState(h)==eSuspended);
    vTaskResume(h);
    CHECK(eTaskGetState(h)==eReady);
    vTaskDelete(h);
    puts("Suspend and resume checked");
}

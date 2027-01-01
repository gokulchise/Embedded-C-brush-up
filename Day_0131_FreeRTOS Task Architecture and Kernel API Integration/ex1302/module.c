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
    CHECK(uxTaskPriorityGet(h)==1);
    vTaskPrioritySet(h,2);
    CHECK(uxTaskPriorityGet(h)==2);
    vTaskPrioritySet(h,1);
    CHECK(uxTaskPriorityGet(h)==1);
    vTaskDelete(h);
    puts("Priority changes 1 -> 2 -> 1 checked");
}

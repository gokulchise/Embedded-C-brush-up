#include "module.h"
#include "demo.h"

static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];
static StaticSemaphore_t semcb;static SemaphoreHandle_t ready;
static void worker(void *arg)
{
    (void)arg;
    /* Application resources already released. */
    CHECK(xSemaphoreGive(ready)==pdTRUE);
    vTaskSuspend(NULL);
    for(;;)vTaskDelay(100);
}
void run_demo(void)
{
    ready=xSemaphoreCreateBinaryStatic(&semcb);CHECK(ready);
    TaskHandle_t h=xTaskCreateStatic(worker,"worker",DEMO_STACK,NULL,1,stack,&tcb);CHECK(h);
    CHECK(xSemaphoreTake(ready,2000)==pdTRUE);
    /* Give lower priority worker a chance to finish suspension. */
    for(unsigned i=0;i<10&&eTaskGetState(h)!=eSuspended;++i)vTaskDelay(1);
    CHECK(eTaskGetState(h)==eSuspended);
    vTaskDelete(h);h=NULL;CHECK(!h);
    puts("worker deleted; storage not recycled");
}

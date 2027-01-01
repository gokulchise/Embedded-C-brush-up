#include "module.h"
#include "demo.h"

static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];
static StaticSemaphore_t semcb;static SemaphoreHandle_t stopped;
static void worker(void *arg)
{
    (void)arg;
    CHECK(ulTaskNotifyTake(pdTRUE,portMAX_DELAY)==1);
    /* Release application resources before acknowledging. */
    CHECK(xSemaphoreGive(stopped)==pdTRUE);
    vTaskSuspend(NULL);
    for(;;)vTaskDelay(100);
}
void run_demo(void)
{
    stopped=xSemaphoreCreateBinaryStatic(&semcb);CHECK(stopped);
    TaskHandle_t h=xTaskCreateStatic(worker,"worker",DEMO_STACK,NULL,1,stack,&tcb);CHECK(h);
    CHECK(xTaskNotifyGive(h)==pdPASS);
    CHECK(xSemaphoreTake(stopped,2000)==pdTRUE);
    /* Acknowledgment proves application cleanup, not kernel deletion. */
    puts("worker acknowledged cleanup");
}

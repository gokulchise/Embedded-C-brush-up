#include "module.h"
#include "demo.h"

static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];static TaskHandle_t supervisor;
static void worker(void *arg){(void)arg;TickType_t phase=xTaskGetTickCount();uint32_t max=0;
 for(unsigned i=0;i<5;++i){(void)xTaskDelayUntil(&phase,10);uint32_t d=(uint32_t)(xTaskGetTickCount()-phase);if(d>max)max=d;}
 CHECK(xTaskNotify(supervisor,max,eSetValueWithOverwrite)==pdPASS);vTaskSuspend(NULL);for(;;)vTaskDelay(100);}

void run_demo(void)
{
supervisor=xTaskGetCurrentTaskHandle();CHECK(xTaskCreateStatic(worker,"profile",DEMO_STACK,NULL,1,stack,&tcb));uint32_t max=0;CHECK(xTaskNotifyWait(0,UINT32_MAX,&max,1000)==pdTRUE);printf("Maximum observed wake lateness: %lu ticks\n",(unsigned long)max);
}

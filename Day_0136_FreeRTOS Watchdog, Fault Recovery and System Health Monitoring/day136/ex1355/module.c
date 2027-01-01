#include "module.h"
#include "demo.h"

typedef struct{unsigned seq;TickType_t stamp;} Beat;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];
static StaticQueue_t qb;static uint8_t storage[4*sizeof(Beat)];static QueueHandle_t q;
static void worker(void *arg)
{
    (void)arg;TickType_t phase=xTaskGetTickCount();
    for(unsigned i=0;i<3;++i){(void)xTaskDelayUntil(&phase,10);Beat b={i,xTaskGetTickCount()};CHECK(xQueueSend(q,&b,0)==pdPASS);}
    vTaskSuspend(NULL);for(;;)vTaskDelay(100);
}
void run_demo(void)
{
    q=xQueueCreateStatic(4,sizeof(Beat),storage,&qb);CHECK(q);
    CHECK(xTaskCreateStatic(worker,"health",DEMO_STACK,NULL,1,stack,&tcb));
    for(unsigned i=0;i<3;++i){Beat b;CHECK(xQueueReceive(q,&b,2000)==pdPASS&&b.seq==i);printf("heartbeat %u at %lu\n",b.seq,(unsigned long)b.stamp);}
}

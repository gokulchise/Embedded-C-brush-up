#include "module.h"
#include "demo.h"

typedef struct {unsigned seq;TickType_t stamp;uint16_t raw;} Sample;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];static StaticQueue_t qb;static uint8_t storage[4*sizeof(Sample)];static QueueHandle_t q;
static void worker(void *ctx)
{
    (void)ctx;TickType_t phase=xTaskGetTickCount();
    for(unsigned i=0;i<5;++i){(void)xTaskDelayUntil(&phase,10);Sample s={i,xTaskGetTickCount(),(uint16_t)(1000U+100U*i)};CHECK(xQueueSend(q,&s,100)==pdPASS);}
    vTaskSuspend(NULL);for(;;)vTaskDelay(100);
}
void run_demo(void){q=xQueueCreateStatic(4,sizeof(Sample),storage,&qb);CHECK(q);CHECK(xTaskCreateStatic(worker,"control",DEMO_STACK,NULL,1,stack,&tcb));for(unsigned i=0;i<5;++i){Sample s;CHECK(xQueueReceive(q,&s,2000)==pdPASS);CHECK(s.seq==i&&s.raw==1000U+100U*i);printf("sample %u: %u\n",i,(unsigned)s.raw);}}

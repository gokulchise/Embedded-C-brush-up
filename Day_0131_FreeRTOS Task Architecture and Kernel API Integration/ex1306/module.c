#include "module.h"
#include "demo.h"

typedef struct {unsigned seq;TickType_t phase;uint16_t raw;} Sample;
static StaticTask_t tcb;
static StackType_t stack[DEMO_STACK];
static StaticQueue_t qcb;
static uint8_t storage[4*sizeof(Sample)];
static QueueHandle_t queue;
static void acquire(void *arg)
{
    (void)arg;
    TickType_t phase=xTaskGetTickCount();
    for (unsigned i=0;i<5;++i) {
        (void)xTaskDelayUntil(&phase,10);
        Sample s={i,phase,(uint16_t)(1000U+100U*i)};
        CHECK(xQueueSend(queue,&s,2000)==pdPASS);
    }
    vTaskSuspend(NULL);
    for (;;) vTaskDelay(100);
}
void run_demo(void)
{
    queue=xQueueCreateStatic(4,sizeof(Sample),storage,&qcb);
    CHECK(queue!=NULL);
    CHECK(xTaskCreateStatic(acquire,"adc",DEMO_STACK,NULL,1,stack,&tcb)!=NULL);
    TickType_t previous=0;
    for(unsigned i=0;i<5;++i) {
        Sample s;
        CHECK(xQueueReceive(queue,&s,2000)==pdPASS);
        CHECK(s.seq==i && s.raw==1000U+100U*i);
        if(i) CHECK((TickType_t)(s.phase-previous)==10);
        previous=s.phase;
        printf("seq=%u raw=%u\n",s.seq,(unsigned)s.raw);
    }
}

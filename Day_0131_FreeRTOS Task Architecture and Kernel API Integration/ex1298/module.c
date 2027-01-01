#include "module.h"
#include "demo.h"

typedef struct {uint16_t raw; QueueHandle_t result;} Context;
static Context ctx;
static StaticTask_t tcb;
static StackType_t stack[DEMO_STACK];
static StaticQueue_t qcb;
static uint8_t storage[sizeof(uint16_t)];
static void worker(void *arg)
{
    const Context *c=arg;
    uint16_t mv=(uint16_t)(((uint32_t)c->raw*3300U+2047U)/4095U);
    CHECK(xQueueSend(c->result,&mv,100)==pdPASS);
    vTaskSuspend(NULL);
    for (;;) vTaskDelay(100);
}
void run_demo(void)
{
    ctx=(Context){2048,xQueueCreateStatic(1,sizeof(uint16_t),storage,&qcb)};
    CHECK(ctx.result!=NULL);
    CHECK(xTaskCreateStatic(worker,"adc",DEMO_STACK,&ctx,1,stack,&tcb)!=NULL);
    uint16_t mv=0;
    CHECK(xQueueReceive(ctx.result,&mv,2000)==pdPASS && mv==1650);
    printf("ADC result: %u mV\n",(unsigned)mv);
}

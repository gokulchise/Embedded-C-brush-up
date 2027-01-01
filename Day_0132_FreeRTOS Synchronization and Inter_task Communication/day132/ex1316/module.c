#include "module.h"
#include "demo.h"

typedef struct {uint16_t seq;uint16_t value;} Sample;
static StaticQueue_t raw_cb,mv_cb;
static uint8_t raw_storage[4*sizeof(Sample)],mv_storage[4*sizeof(Sample)];
static QueueHandle_t raw_q,mv_q;
static StaticTask_t producer_tcb,processor_tcb;
static StackType_t producer_stack[DEMO_STACK],processor_stack[DEMO_STACK];
static void producer(void *arg)
{
    (void)arg;
    for(uint16_t i=0;i<16;++i){
        Sample s={i,(uint16_t)(i*256U)};
        CHECK(xQueueSend(raw_q,&s,2000)==pdPASS);
    }
    vTaskSuspend(NULL);
    for(;;) vTaskDelay(100);
}
static void processor(void *arg)
{
    (void)arg;
    for(unsigned i=0;i<16;++i){
        Sample s;
        CHECK(xQueueReceive(raw_q,&s,2000)==pdPASS);
        CHECK(s.value<=4095);
        s.value=(uint16_t)(((uint32_t)s.value*3300U+2047U)/4095U);
        CHECK(xQueueSend(mv_q,&s,2000)==pdPASS);
    }
    vTaskSuspend(NULL);
    for(;;) vTaskDelay(100);
}
void run_demo(void)
{
    raw_q=xQueueCreateStatic(4,sizeof(Sample),raw_storage,&raw_cb);
    mv_q=xQueueCreateStatic(4,sizeof(Sample),mv_storage,&mv_cb);
    CHECK(raw_q!=NULL&&mv_q!=NULL);
    CHECK(xTaskCreateStatic(producer,"adc",DEMO_STACK,NULL,1,producer_stack,&producer_tcb)!=NULL);
    CHECK(xTaskCreateStatic(processor,"filter",DEMO_STACK,NULL,2,processor_stack,&processor_tcb)!=NULL);
    for(uint16_t i=0;i<16;++i){
        Sample s;
        CHECK(xQueueReceive(mv_q,&s,2000)==pdPASS);
        CHECK(s.seq==i);
        CHECK(s.value==((uint32_t)i*256U*3300U+2047U)/4095U);
        printf("seq=%u mv=%u\n",(unsigned)s.seq,(unsigned)s.value);
    }
    CHECK(uxQueueMessagesWaiting(raw_q)==0&&uxQueueMessagesWaiting(mv_q)==0);
    puts("16 ordered telemetry records checked");
}

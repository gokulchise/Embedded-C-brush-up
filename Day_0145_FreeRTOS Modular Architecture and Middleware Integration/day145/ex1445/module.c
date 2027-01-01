#include "module.h"
#include "demo.h"

typedef struct {unsigned id;uint16_t value;} Msg;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];static StaticQueue_t cb[2];static uint8_t buf[2][4*sizeof(Msg)];static QueueHandle_t q[2];
static void worker(void *arg){(void)arg;for(unsigned i=0;i<4;++i){Msg m;CHECK(xQueueReceive(q[0],&m,1000)==pdPASS);m.value=(uint16_t)(m.value+1U);CHECK(xQueueSend(q[1],&m,1000)==pdPASS);}vTaskSuspend(NULL);for(;;)vTaskDelay(100);}

void run_demo(void)
{
for(unsigned i=0;i<2;++i){q[i]=xQueueCreateStatic(4,sizeof(Msg),buf[i],&cb[i]);CHECK(q[i]);}CHECK(xTaskCreateStatic(worker,"middle",DEMO_STACK,NULL,1,stack,&tcb));for(unsigned i=0;i<4;++i){Msg m={i,(uint16_t)i};CHECK(xQueueSend(q[0],&m,0)==pdPASS);}for(unsigned i=0;i<4;++i){Msg m;CHECK(xQueueReceive(q[1],&m,1000)==pdPASS&&m.id==i&&m.value==i+1);}puts("Middleware service: four correlated responses");
}

#include "module.h"
#include "demo.h"

typedef struct {unsigned id;uint16_t raw;} Msg;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];
static StaticQueue_t a,b;static uint8_t sa[4*sizeof(Msg)],sb[4*sizeof(Msg)];static QueueHandle_t req,resp;
static void worker(void *ctx)
{
    (void)ctx;for(unsigned i=0;i<6;++i){Msg m;CHECK(xQueueReceive(req,&m,2000)==pdPASS);m.raw=(uint16_t)(m.raw+1U);CHECK(xQueueSend(resp,&m,2000)==pdPASS);}
    vTaskSuspend(NULL);for(;;)vTaskDelay(100);
}
void run_demo(void)
{
    req=xQueueCreateStatic(4,sizeof(Msg),sa,&a);resp=xQueueCreateStatic(4,sizeof(Msg),sb,&b);CHECK(req&&resp);
    CHECK(xTaskCreateStatic(worker,"bus",DEMO_STACK,NULL,1,stack,&tcb));
    for(unsigned i=0;i<6;++i){Msg m={i,(uint16_t)i};CHECK(xQueueSend(req,&m,2000)==pdPASS);CHECK(xQueueReceive(resp,&m,2000)==pdPASS);CHECK(m.id==i&&m.raw==i+1U);}puts("6 owner-task replies: PASS");
}

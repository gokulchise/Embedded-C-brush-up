#include "module.h"
#include "demo.h"

typedef struct {unsigned id,value;} Msg;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];static StaticQueue_t cb1,cb2;static uint8_t mem1[4*sizeof(Msg)],mem2[4*sizeof(Msg)];static QueueHandle_t in,out;
static void worker(void *ctx){(void)ctx;for(unsigned i=0;i<4;++i){Msg m;CHECK(xQueueReceive(in,&m,1000)==pdPASS);CHECK(m.value<=4095);m.value*=2;CHECK(xQueueSend(out,&m,1000)==pdPASS);}vTaskSuspend(NULL);for(;;)vTaskDelay(100);}
void run_demo(void){in=xQueueCreateStatic(4,sizeof(Msg),mem1,&cb1);out=xQueueCreateStatic(4,sizeof(Msg),mem2,&cb2);CHECK(in&&out);CHECK(xTaskCreateStatic(worker,"net",DEMO_STACK,NULL,1,stack,&tcb));for(unsigned i=0;i<4;++i){Msg m={i,100+i};CHECK(xQueueSend(in,&m,100)==pdPASS);}for(unsigned i=0;i<4;++i){Msg m;CHECK(xQueueReceive(out,&m,1000)==pdPASS&&m.id==i&&m.value==2*(100+i));}puts("4 network owner responses: PASS");}

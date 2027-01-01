#include "module.h"
#include "demo.h"

typedef struct {unsigned seq;TickType_t planned,actual;} Event;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];static StaticQueue_t cb;static uint8_t buf[4*sizeof(Event)];static QueueHandle_t q;
static void worker(void *arg){(void)arg;TickType_t p=xTaskGetTickCount();for(unsigned i=0;i<5;++i){(void)xTaskDelayUntil(&p,10);Event e={i,p,xTaskGetTickCount()};CHECK(xQueueSend(q,&e,100)==pdPASS);}vTaskSuspend(NULL);for(;;)vTaskDelay(100);}

void run_demo(void)
{
q=xQueueCreateStatic(4,sizeof(Event),buf,&cb);CHECK(q);CHECK(xTaskCreateStatic(worker,"trace",DEMO_STACK,NULL,1,stack,&tcb));TickType_t last=0;for(unsigned i=0;i<5;++i){Event e;CHECK(xQueueReceive(q,&e,1000)==pdPASS);CHECK(e.seq==i);if(i)CHECK((TickType_t)(e.planned-last)==10);last=e.planned;printf("seq=%u lateness=%lu\n",i,(unsigned long)(TickType_t)(e.actual-e.planned));}
}

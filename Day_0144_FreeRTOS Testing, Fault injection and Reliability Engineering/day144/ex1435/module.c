#include "module.h"
#include "demo.h"

typedef struct {unsigned seq;bool ok;} Report;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];static StaticQueue_t cb;static uint8_t buf[4*sizeof(Report)];static QueueHandle_t q;
static void worker(void *arg){(void)arg;for(unsigned i=0;i<4;++i){Report r={i,i!=1};CHECK(xQueueSend(q,&r,100)==pdPASS);vTaskDelay(1);}vTaskSuspend(NULL);for(;;)vTaskDelay(100);}

void run_demo(void)
{
q=xQueueCreateStatic(4,sizeof(Report),buf,&cb);CHECK(q);CHECK(xTaskCreateStatic(worker,"inject",DEMO_STACK,NULL,1,stack,&tcb));unsigned failed=0;for(unsigned i=0;i<4;++i){Report r;CHECK(xQueueReceive(q,&r,1000)==pdPASS);CHECK(r.seq==i&&r.ok==(i!=1));if(!r.ok)++failed;}CHECK(failed==1);puts("Scripted fault worker: one expected failure");
}

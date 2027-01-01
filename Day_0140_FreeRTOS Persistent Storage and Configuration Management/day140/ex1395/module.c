#include "module.h"
#include "demo.h"

typedef struct {unsigned expected,value;} Request;
typedef struct {unsigned revision;bool ok;} Reply;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];static StaticQueue_t qb,rb;static uint8_t qm[4*sizeof(Request)],rm[4*sizeof(Reply)];static QueueHandle_t q,r;
static void worker(void *ctx){(void)ctx;unsigned revision=0;for(unsigned i=0;i<4;++i){Request a;CHECK(xQueueReceive(q,&a,1000)==pdPASS);bool ok=a.expected==revision&&a.value<=1000;if(ok)++revision;Reply b={revision,ok};CHECK(xQueueSend(r,&b,1000)==pdPASS);}vTaskSuspend(NULL);for(;;)vTaskDelay(100);}
void run_demo(void){q=xQueueCreateStatic(4,sizeof(Request),qm,&qb);r=xQueueCreateStatic(4,sizeof(Reply),rm,&rb);CHECK(q&&r);CHECK(xTaskCreateStatic(worker,"config",DEMO_STACK,NULL,1,stack,&tcb));const Request a[4]={{0,100},{0,200},{1,2000},{1,300}};const unsigned rev[4]={1,1,1,2};for(unsigned i=0;i<4;++i){CHECK(xQueueSend(q,&a[i],100)==pdPASS);Reply b;CHECK(xQueueReceive(r,&b,1000)==pdPASS&&b.revision==rev[i]&&b.ok==(i==0||i==3));}puts("4 configuration owner replies: PASS");}

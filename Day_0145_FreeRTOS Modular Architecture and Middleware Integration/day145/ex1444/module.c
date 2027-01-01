#include "module.h"
#include "demo.h"

typedef void (*Handle)(void *,uint16_t);
static unsigned pump(QueueHandle_t q,unsigned budget,Handle h,void *ctx){unsigned n=0;uint16_t v;while(n<budget&&xQueueReceive(q,&v,0)==pdPASS){h(ctx,v);++n;}return n;}
typedef struct {unsigned n;} Mock;
static void handle(void *ctx,uint16_t v){Mock *m=ctx;CHECK(v==m->n++);}

void run_demo(void)
{
static StaticQueue_t cb;static uint8_t buf[8*sizeof(uint16_t)];unsigned n=0;for(unsigned fill=0;fill<=8;++fill)for(unsigned budget=0;budget<16;++budget){QueueHandle_t q=xQueueCreateStatic(8,sizeof(uint16_t),buf,&cb);CHECK(q);for(uint16_t v=0;v<fill;++v)CHECK(xQueueSend(q,&v,0)==pdPASS);Mock m={0};unsigned k=fill<budget?fill:budget;CHECK(pump(q,budget,handle,&m)==k&&m.n==k&&uxQueueMessagesWaiting(q)==fill-k);++n;}printf("%u service pump configurations: PASS\n",n);
}

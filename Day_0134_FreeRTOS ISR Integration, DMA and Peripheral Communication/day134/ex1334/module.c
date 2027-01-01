#include "module.h"
#include "demo.h"

typedef struct {uint32_t token;uint16_t count;bool ok;} Completion;
BaseType_t dma_done(QueueHandle_t q,Completion c,BaseType_t *woken){return xQueueSendFromISR(q,&c,woken);}
bool accept(uint32_t expected,Completion c){return expected!=0 && c.token==expected && c.ok && c.count==16;}
void run_demo(void)
{
    unsigned count=0;
    for(uint32_t t=1;t<=256;++t)for(uint32_t k=0;k<=256;++k){Completion c={k,16,true};CHECK(accept(t,c)==(t==k));++count;}
#ifdef HOST_DOUBLE
    StaticQueue_t cb;uint8_t data[sizeof(Completion)];QueueHandle_t q=xQueueCreateStatic(1,sizeof(Completion),data,&cb);BaseType_t w=pdFALSE;
    Completion c={12,16,true},v={0};CHECK(dma_done(q,c,&w)==pdPASS);CHECK(dma_done(q,c,&w)==pdFAIL);CHECK(xQueueReceive(q,&v,0)==pdPASS && accept(12,v));
#endif
    printf("%u DMA token pairs: PASS\n",count);
}

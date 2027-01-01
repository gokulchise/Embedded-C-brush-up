#include "module.h"
#include "demo.h"

typedef struct {uint32_t id;uint8_t bytes[8];} Request;
void run_demo(void)
{
    static StaticQueue_t cb;static uint8_t storage[4*sizeof(Request)];
    QueueHandle_t q=xQueueCreateStatic(4,sizeof(Request),storage,&cb);CHECK(q);
    for(unsigned k=0;k<1000;++k){
        for(unsigned i=0;i<4;++i){Request r={k*4+i,{0}};r.bytes[0]=(uint8_t)i;CHECK(xQueueSend(q,&r,0)==pdPASS);memset(&r,0,sizeof r);}
        for(unsigned i=0;i<4;++i){Request r;CHECK(xQueueReceive(q,&r,0)==pdPASS);CHECK(r.id==k*4+i&&r.bytes[0]==i);}
    }
    puts("4000 copied requests: PASS");
}

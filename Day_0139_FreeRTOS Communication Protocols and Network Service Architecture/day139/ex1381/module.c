#include "module.h"
#include "demo.h"

typedef struct {uint32_t id;uint16_t value;} Msg;
void run_demo(void){static StaticQueue_t cb;static uint8_t mem[4*sizeof(Msg)];QueueHandle_t q=xQueueCreateStatic(4,sizeof(Msg),mem,&cb);CHECK(q);for(unsigned k=0;k<1000;++k){for(unsigned i=0;i<4;++i){Msg m={4*k+i,(uint16_t)i};CHECK(xQueueSend(q,&m,0)==pdPASS);}Msg m={99,99};CHECK(xQueueSend(q,&m,0)!=pdPASS);for(unsigned i=0;i<4;++i){CHECK(xQueuePeek(q,&m,0)==pdPASS&&m.id==4*k+i);CHECK(xQueueReceive(q,&m,0)==pdPASS&&m.id==4*k+i&&m.value==i);}}puts("4000 queued deliveries; 1000 full rejections: PASS");}

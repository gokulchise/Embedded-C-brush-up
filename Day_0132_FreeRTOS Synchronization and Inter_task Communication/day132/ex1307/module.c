#include "module.h"
#include "demo.h"

void run_demo(void)
{
    static StaticQueue_t cb;
    static uint8_t storage[4*sizeof(uint16_t)];
    QueueHandle_t q=xQueueCreateStatic(4,sizeof(uint16_t),storage,&cb);
    CHECK(q!=NULL);
    for(uint16_t i=0;i<4;++i) CHECK(xQueueSend(q,&i,0)==pdPASS);
    uint16_t v=99;
    CHECK(xQueueSend(q,&v,0)==pdFAIL);
    for(uint16_t i=0;i<4;++i) CHECK(xQueueReceive(q,&v,0)==pdPASS&&v==i);
    CHECK(xQueueReceive(q,&v,0)==pdFAIL);
    puts("FIFO order and full/empty rejection checked");
}

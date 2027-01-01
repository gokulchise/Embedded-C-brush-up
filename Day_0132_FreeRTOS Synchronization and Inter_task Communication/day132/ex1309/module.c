#include "module.h"
#include "demo.h"

void run_demo(void)
{
    static StaticQueue_t cb;
    static uint8_t storage[sizeof(uint16_t)];
    QueueHandle_t q=xQueueCreateStatic(1,sizeof(uint16_t),storage,&cb);
    CHECK(q!=NULL);
    for(uint16_t i=100;i<=300;i=(uint16_t)(i+100)) CHECK(xQueueOverwrite(q,&i)==pdPASS);
    uint16_t v=0;
    CHECK(uxQueueMessagesWaiting(q)==1);
    CHECK(xQueueReceive(q,&v,0)==pdPASS&&v==300);
    puts("Latest measurement: 300");
}

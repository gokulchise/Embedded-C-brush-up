#include "module.h"
#include "demo.h"

void run_demo(void)
{
    static StaticQueue_t cb;
    static uint8_t storage[2*sizeof(uint16_t)];
    QueueHandle_t q=xQueueCreateStatic(2,sizeof(uint16_t),storage,&cb);
    CHECK(q!=NULL);
    uint16_t x=42,y=0;
    CHECK(xQueueSend(q,&x,0)==pdPASS);
    CHECK(xQueuePeek(q,&y,0)==pdPASS&&y==42);
    CHECK(uxQueueMessagesWaiting(q)==1);
    CHECK(xQueueReceive(q,&y,0)==pdPASS&&y==42);
    CHECK(uxQueueMessagesWaiting(q)==0);
    puts("Peek preserves occupancy; receive consumes item");
}

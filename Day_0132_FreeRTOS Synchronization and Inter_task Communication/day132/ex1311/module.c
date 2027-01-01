#include "module.h"
#include "demo.h"

void run_demo(void)
{
    static StaticSemaphore_t cb;
    SemaphoreHandle_t s=xSemaphoreCreateCountingStatic(3,2,&cb);
    CHECK(s!=NULL);
    CHECK(xSemaphoreTake(s,0)==pdTRUE);
    CHECK(xSemaphoreTake(s,0)==pdTRUE);
    CHECK(xSemaphoreTake(s,0)==pdFALSE);
    for(unsigned i=0;i<3;++i) CHECK(xSemaphoreGive(s)==pdTRUE);
    CHECK(xSemaphoreGive(s)==pdFALSE);
    puts("Counting semaphore capacity 3 checked");
}

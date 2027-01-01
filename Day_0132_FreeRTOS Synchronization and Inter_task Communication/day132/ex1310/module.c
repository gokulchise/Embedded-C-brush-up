#include "module.h"
#include "demo.h"

void run_demo(void)
{
    static StaticSemaphore_t cb;
    SemaphoreHandle_t s=xSemaphoreCreateBinaryStatic(&cb);
    CHECK(s!=NULL);
    CHECK(xSemaphoreTake(s,0)==pdFALSE);
    CHECK(xSemaphoreGive(s)==pdTRUE);
    CHECK(xSemaphoreGive(s)==pdFALSE);
    CHECK(xSemaphoreTake(s,0)==pdTRUE);
    CHECK(xSemaphoreTake(s,0)==pdFALSE);
    puts("Binary semaphore empty/full transitions checked");
}

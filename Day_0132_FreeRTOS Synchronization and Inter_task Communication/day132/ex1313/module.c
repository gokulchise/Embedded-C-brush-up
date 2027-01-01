#include "module.h"
#include "demo.h"

void run_demo(void)
{
    static StaticSemaphore_t cb;
    SemaphoreHandle_t s=xSemaphoreCreateRecursiveMutexStatic(&cb);
    CHECK(s!=NULL);
    CHECK(xSemaphoreTakeRecursive(s,0)==pdTRUE);
    CHECK(xSemaphoreTakeRecursive(s,0)==pdTRUE);
    CHECK(xSemaphoreGiveRecursive(s)==pdTRUE);
    CHECK(xSemaphoreGiveRecursive(s)==pdTRUE);
    CHECK(xSemaphoreTakeRecursive(s,0)==pdTRUE);
    CHECK(xSemaphoreGiveRecursive(s)==pdTRUE);
    puts("Recursive acquisition/release balance checked");
}

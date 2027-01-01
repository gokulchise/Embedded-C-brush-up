#include "module.h"
#include "demo.h"

void run_demo(void)
{
    UBaseType_t words=uxTaskGetStackHighWaterMark(NULL);
    CHECK(words<=DEMO_STACK);
    printf("Reported unused stack units: %u (port dependent)\n",(unsigned)words);
}

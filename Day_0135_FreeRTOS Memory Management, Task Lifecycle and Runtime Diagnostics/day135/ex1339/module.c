#include "module.h"
#include "demo.h"

void run_demo(void)
{
    UBaseType_t words=uxTaskGetStackHighWaterMark(NULL);
    CHECK((uint64_t)words<=DEMO_STACK);
    printf("stack minimum unused: %lu words, %llu bytes\n",(unsigned long)words,(unsigned long long)words*sizeof(StackType_t));
}

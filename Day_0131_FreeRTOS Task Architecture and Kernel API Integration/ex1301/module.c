#include "module.h"
#include "demo.h"

void run_demo(void)
{
    TickType_t phase=xTaskGetTickCount();
    for (unsigned i=0;i<8;++i) {
        TickType_t old=phase;
        (void)xTaskDelayUntil(&phase,10);
        CHECK((TickType_t)(phase-old)==10);
    }
    puts("8 periodic phase increments checked");
}

#include "module.h"
#include "demo.h"

void run_demo(void)
{
    for (TickType_t d=1;d<=8;++d) {
        TickType_t start=xTaskGetTickCount();
        vTaskDelay(d);
        CHECK((TickType_t)(xTaskGetTickCount()-start)>=d);
    }
    puts("8 relative delays checked");
}

#include "module.h"
#include "demo.h"

void run_demo(void)
{
    TaskHandle_t self=xTaskGetCurrentTaskHandle();
    for(unsigned i=0;i<3;++i) CHECK(xTaskNotifyGive(self)==pdPASS);
    CHECK(ulTaskNotifyTake(pdFALSE,0)==3);
    CHECK(ulTaskNotifyTake(pdTRUE,0)==2);
    CHECK(ulTaskNotifyTake(pdTRUE,0)==0);
    puts("Notification counts returned: 3, 2, 0");
}

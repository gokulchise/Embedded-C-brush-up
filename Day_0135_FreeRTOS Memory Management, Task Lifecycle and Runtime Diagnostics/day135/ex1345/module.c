#include "module.h"
#include "demo.h"

void run_demo(void)
{
    TaskStatus_t s;
    vTaskGetInfo(xTaskGetCurrentTaskHandle(),&s,pdFALSE,eInvalid);
    CHECK(s.xHandle==xTaskGetCurrentTaskHandle());
    printf("task=%s priority=%lu state=%d\n",s.pcTaskName,(unsigned long)s.uxCurrentPriority,(int)s.eCurrentState);
}

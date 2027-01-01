#include "module.h"
#include "demo.h"

void run_demo(void)
{
    TaskHandle_t self=xTaskGetCurrentTaskHandle();
    for(uint32_t i=0;i<4096;++i){
        uint32_t v=UINT32_MAX;
        CHECK(xTaskNotify(self,i,eSetValueWithoutOverwrite)==pdPASS);
        CHECK(xTaskNotify(self,i+1,eSetValueWithoutOverwrite)==pdFAIL);
        CHECK(xTaskNotifyWait(0,UINT32_MAX,&v,0)==pdTRUE && v==i);
    }
    puts("4096 no-overwrite mailbox values: PASS");
}

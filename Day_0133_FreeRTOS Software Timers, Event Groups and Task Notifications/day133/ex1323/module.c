#include "module.h"
#include "demo.h"

void run_demo(void)
{
    TaskHandle_t self=xTaskGetCurrentTaskHandle();
    for(uint32_t a=0;a<16;++a)for(uint32_t b=0;b<16;++b){
        uint32_t v=UINT32_MAX;
        CHECK(xTaskNotify(self,a,eSetBits)==pdPASS);
        CHECK(xTaskNotify(self,b,eSetBits)==pdPASS);
        CHECK(xTaskNotifyWait(0,UINT32_MAX,&v,0)==pdTRUE);
        CHECK(v==(a|b));
        CHECK(xTaskNotifyWait(0,UINT32_MAX,&v,0)==pdFALSE);
    }
    puts("256 notification bit pairs: PASS");
}

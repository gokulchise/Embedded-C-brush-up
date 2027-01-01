#include "module.h"
#include "demo.h"

void completion(TaskHandle_t task,BaseType_t *woken){vTaskNotifyGiveFromISR(task,woken);}
void run_demo(void)
{
#ifdef HOST_DOUBLE
    TaskHandle_t self=xTaskGetCurrentTaskHandle();BaseType_t w=pdFALSE;
    for(uint32_t n=1;n<=64;++n){for(uint32_t i=0;i<n;++i)completion(self,&w);CHECK(ulTaskNotifyTake(pdTRUE,0)==n);CHECK(ulTaskNotifyTake(pdTRUE,0)==0);}
    puts("2080 ISR notifications in 64 batches: PASS");
#else
    puts("Connect completion adapter to hardware interrupt.");
#endif
}

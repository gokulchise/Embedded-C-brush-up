#include "module.h"
#include "demo.h"

BaseType_t irq_event(TaskHandle_t task,uint32_t bits,BaseType_t *woken)
{return xTaskNotifyFromISR(task,bits,eSetBits,woken);}
void run_demo(void)
{
#ifdef HOST_DOUBLE
    TaskHandle_t self=xTaskGetCurrentTaskHandle();BaseType_t w=pdFALSE;
    for(uint32_t a=0;a<16;++a)for(uint32_t b=0;b<16;++b){uint32_t v=0;CHECK(irq_event(self,a,&w)==pdPASS);CHECK(irq_event(self,b,&w)==pdPASS);CHECK(xTaskNotifyWait(0,UINT32_MAX,&v,0)==pdTRUE&&v==(a|b));}
    puts("256 ISR event bit pairs: PASS");
#else
    puts("Connect irq_event to peripheral ISR.");
#endif
}

#include "module.h"
#include "demo.h"

BaseType_t adc_ready(SemaphoreHandle_t s,BaseType_t *woken){return xSemaphoreGiveFromISR(s,woken);}
void run_demo(void)
{
#ifdef HOST_DOUBLE
    StaticSemaphore_t cb;SemaphoreHandle_t s=xSemaphoreCreateBinaryStatic(&cb);BaseType_t w=pdFALSE;
    for(unsigned i=0;i<1000;++i){CHECK(adc_ready(s,&w)==pdPASS);CHECK(adc_ready(s,&w)==pdFAIL);CHECK(xSemaphoreTake(s,0)==pdTRUE);CHECK(xSemaphoreTake(s,0)==pdFALSE);}
    puts("1000 binary ISR handoff cycles: PASS");
#else
    puts("Connect adc_ready to physical ISR; ISR not simulated on kernel.");
#endif
}

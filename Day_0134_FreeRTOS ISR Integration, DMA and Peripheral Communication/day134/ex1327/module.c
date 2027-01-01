#include "module.h"
#include "demo.h"

BaseType_t uart_rx(QueueHandle_t q,uint8_t byte,BaseType_t *woken)
{
    return xQueueSendFromISR(q,&byte,woken);
}
void run_demo(void)
{
#ifdef HOST_DOUBLE
    StaticQueue_t qb;uint8_t data[4];QueueHandle_t q=xQueueCreateStatic(4,1,data,&qb);
    BaseType_t w=pdFALSE;
    for(unsigned i=0;i<256;i+=4){
        for(unsigned j=0;j<4;++j)CHECK(uart_rx(q,(uint8_t)(i+j),&w)==pdPASS);
        CHECK(uart_rx(q,0,&w)==pdFAIL);
        for(unsigned j=0;j<4;++j){uint8_t v=0;CHECK(xQueueReceive(q,&v,0)==pdPASS && v==i+j);}
    }
    puts("256 UART bytes; 64 full-queue rejections: PASS");
#else
    puts("ISR adapter supplied; connect to physical UART ISR before execution.");
#endif
}

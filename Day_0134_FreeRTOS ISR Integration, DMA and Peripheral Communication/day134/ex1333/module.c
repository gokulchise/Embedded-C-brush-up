#include "module.h"
#include "demo.h"
#include "stream_buffer.h"

size_t uart_span(StreamBufferHandle_t s,const uint8_t *data,size_t n,BaseType_t *woken)
{return xStreamBufferSendFromISR(s,data,n,woken);}
void run_demo(void)
{
#ifdef HOST_DOUBLE
    StaticStreamBuffer_t cb;uint8_t mem[9];StreamBufferHandle_t s=xStreamBufferCreateStatic(sizeof mem,1,mem,&cb);CHECK(s);
    BaseType_t w=pdFALSE;uint8_t a[12],b[12];for(unsigned i=0;i<12;++i)a[i]=(uint8_t)i;
    for(unsigned i=0;i<1000;++i){CHECK(uart_span(s,a,12,&w)==8);CHECK(xStreamBufferReceive(s,b,3,0)==3&&!memcmp(a,b,3));CHECK(uart_span(s,a+8,4,&w)==3);CHECK(xStreamBufferReceive(s,b,8,0)==8&&!memcmp(a+3,b,8));CHECK(xStreamBufferReceive(s,b,1,0)==0);}
    puts("1000 stream partial-write and wrap cycles: PASS");
#else
    puts("Connect stream producer to ISR and a single consumer task.");
#endif
}

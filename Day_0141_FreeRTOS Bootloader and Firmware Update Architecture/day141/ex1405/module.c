#include "module.h"
#include "demo.h"

typedef struct {unsigned off;uint8_t data[4];} Chunk;
static StaticTask_t tcb;static StackType_t stack[DEMO_STACK];
static StaticQueue_t iq,oq;static uint8_t im[4*sizeof(Chunk)],om[4*sizeof(unsigned)];static QueueHandle_t in,out;
static void worker(void *arg){(void)arg;uint8_t image[16]={0};unsigned next=0;
 for(unsigned i=0;i<4;++i){Chunk c;CHECK(xQueueReceive(in,&c,1000)==pdPASS);unsigned ok=0;
 if(c.off==next&&next<=12){memcpy(image+next,c.data,4);next+=4;ok=1;}CHECK(xQueueSend(out,&ok,1000)==pdPASS);}
 CHECK(next==16&&image[15]==15);vTaskSuspend(NULL);for(;;)vTaskDelay(100);}

void run_demo(void)
{
in=xQueueCreateStatic(4,sizeof(Chunk),im,&iq);out=xQueueCreateStatic(4,sizeof(unsigned),om,&oq);CHECK(in&&out);
CHECK(xTaskCreateStatic(worker,"stage",DEMO_STACK,NULL,1,stack,&tcb));
for(unsigned i=0;i<4;++i){Chunk c={.off=4*i};for(unsigned j=0;j<4;++j)c.data[j]=(uint8_t)(4*i+j);CHECK(xQueueSend(in,&c,100)==pdPASS);}
for(unsigned i=0;i<4;++i){unsigned ok;CHECK(xQueueReceive(out,&ok,1000)==pdPASS&&ok==1);}
puts("16 bytes staged by owner task: PASS");
}

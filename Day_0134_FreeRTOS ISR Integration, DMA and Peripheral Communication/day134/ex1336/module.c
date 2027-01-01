#include "module.h"
#include "demo.h"

enum {EVENT=1,LOSS=2};
typedef struct {uint32_t token;uint16_t count;bool ok;} Completion;
typedef enum {IDLE,BUSY,DONE,FAULT} State;
typedef struct {State state;uint32_t token;} Service;
bool start(Service *s)
{
    if((s->state!=IDLE&&s->state!=DONE)||s->token==UINT32_MAX)return false;
    ++s->token;s->state=BUSY;return true;
}
void observe(Service *s,uint32_t bits)
{
    if(bits&LOSS)s->state=FAULT;
}
void complete(Service *s,Completion c)
{
    if(s->state!=BUSY||c.token!=s->token)return;
    s->state=c.ok&&c.count==16?DONE:FAULT;
}
bool reconcile(Service *s,bool quiescent)
{
    if(s->state!=FAULT||!quiescent)return false;
    s->state=IDLE;return true;
}
BaseType_t dma_isr(QueueHandle_t q,TaskHandle_t task,Completion c,BaseType_t *woken)
{
    BaseType_t ok=xQueueSendFromISR(q,&c,woken);
    (void)xTaskNotifyFromISR(task,ok==pdPASS?EVENT:LOSS,eSetBits,woken);
    return ok;
}
/* A single task owns the service; loss takes precedence over queued records. */
void dispatch(Service *s,QueueHandle_t q,uint32_t bits)
{
    observe(s,bits);Completion c;
    /* At most four reads per invocation; queue configured for four records. */
    for(unsigned i=0;i<4&&xQueueReceive(q,&c,0)==pdPASS;++i)complete(s,c);
}
void run_demo(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<46656;++h){Service s={0};unsigned ref=0;uint32_t gen=0;unsigned x=h;
        for(unsigned i=0;i<6;++i){unsigned op=x%6;x/=6;
            switch(op){
            case 0:{bool ok=ref==0||ref==2;CHECK(start(&s)==ok);if(ok){++gen;ref=1;}break;}
            case 1:complete(&s,(Completion){gen,16,true});if(ref==1)ref=2;break;
            case 2:complete(&s,(Completion){gen,15,true});if(ref==1)ref=3;break;
            case 3:complete(&s,(Completion){gen-1U,16,true});break;
            case 4:observe(&s,LOSS);ref=3;break;
            case 5:{bool ok=ref==3;CHECK(reconcile(&s,true)==ok);if(ok)ref=0;break;}
            default:abort();}
            CHECK((unsigned)s.state==ref&&s.token==gen);++checks;
        }
    }
    Service retired={IDLE,UINT32_MAX};CHECK(!start(&retired));
#ifdef HOST_DOUBLE
    StaticQueue_t qb;uint8_t data[4*sizeof(Completion)];QueueHandle_t q=xQueueCreateStatic(4,sizeof(Completion),data,&qb);TaskHandle_t self=xTaskGetCurrentTaskHandle();BaseType_t w=pdFALSE;Service s={0};CHECK(start(&s));
    for(unsigned i=0;i<4;++i)CHECK(dma_isr(q,self,(Completion){s.token,16,true},&w)==pdPASS);
    CHECK(dma_isr(q,self,(Completion){s.token,16,true},&w)==pdFAIL);uint32_t bits=0;CHECK(xTaskNotifyWait(0,UINT32_MAX,&bits,0)==pdTRUE && bits==(EVENT|LOSS));dispatch(&s,q,bits);CHECK(s.state==FAULT&&uxQueueMessagesWaiting(q)==0);CHECK(!reconcile(&s,false));CHECK(reconcile(&s,true));
#endif
    printf("%u DMA service state checks; generation exhaustion: PASS\n",checks);
}

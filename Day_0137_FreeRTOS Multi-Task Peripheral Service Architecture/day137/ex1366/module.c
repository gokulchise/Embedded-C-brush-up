#include "module.h"
#include "demo.h"

typedef enum {IDLE,BUSY,DONE,FAULT} State;
typedef struct {State state;uint32_t token,stamp;uint16_t data;} Service;
typedef struct {uint32_t token;uint16_t data;bool ok;} Reply;
static bool start(Service *s,uint32_t now){if((s->state!=IDLE&&s->state!=DONE)||s->token==UINT32_MAX)return false;++s->token;s->stamp=now;s->state=BUSY;return true;}
static void poll(Service *s,uint32_t now){if(s->state==BUSY&&now-s->stamp>=5U)s->state=FAULT;}
static bool complete(Service *s,uint32_t now,Reply r)
{
    poll(s,now);if(s->state!=BUSY||r.token!=s->token)return false;
    if(!r.ok||r.data>4095){s->state=FAULT;return false;}
    s->data=r.data;s->state=DONE;return true;
}
static bool recover(Service *s,bool quiet){if(s->state!=FAULT||!quiet)return false;s->state=IDLE;return true;}
void run_demo(void)
{
    unsigned n=0;for(unsigned age=0;age<16;++age)for(unsigned d=0;d<4096;++d)for(unsigned f=0;f<4;++f){Service s={0};uint32_t now=UINT32_MAX-2;CHECK(start(&s,now));Reply r={f&1U?0U:s.token,(uint16_t)d,(f&2U)==0};bool ok=age<5&&f==0;CHECK(complete(&s,now+age,r)==ok);State ref=age>=5?FAULT:(f&1U)?BUSY:(f&2U)?FAULT:DONE;CHECK(s.state==ref);CHECK(s.data==(ok?d:0U));if(ref==FAULT){CHECK(!start(&s,now+age));CHECK(!recover(&s,false));CHECK(recover(&s,true));CHECK(start(&s,now+age)&&s.token==2);}++n;}
    static StaticQueue_t cb;static uint8_t storage[4*sizeof(Reply)];QueueHandle_t q=xQueueCreateStatic(4,sizeof(Reply),storage,&cb);CHECK(q);Service s={0};CHECK(start(&s,0));Reply r={1,2048,true};CHECK(xQueueSend(q,&r,0)==pdPASS);CHECK(xQueueReceive(q,&r,0)==pdPASS&&complete(&s,2,r));CHECK(s.data==2048);CHECK(start(&s,3));poll(&s,8);CHECK(s.state==FAULT);
    printf("%u async transaction cases; queue handoff: PASS\n",n);
}

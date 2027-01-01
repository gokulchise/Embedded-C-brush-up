#include "module.h"
#include "demo.h"

typedef enum {STOPPED,RUNNING,FAULT} Mode;
typedef struct {Mode mode;uint32_t stamp;uint16_t raw;bool valid,on;} Control;
typedef struct {uint32_t stamp;uint16_t raw;bool valid;} Sample;
static bool fresh(const Control *c,uint32_t now){return c->valid&&now-c->stamp<5U;}
static void fail(Control *c){c->mode=FAULT;c->on=false;c->valid=false;}
static void poll(Control *c,uint32_t now,bool trip){if(trip||(c->mode==RUNNING&&!fresh(c,now)))fail(c);}
static void sample(Control *c,Sample s,uint32_t now)
{
    poll(c,now,false);
    if(!s.valid||s.raw>4095||now-s.stamp>=5U){fail(c);return;}
    c->stamp=s.stamp;c->raw=s.raw;c->valid=true;
    if(c->mode==RUNNING){if(s.raw<=1000)c->on=true;else if(s.raw>=3000)c->on=false;}
}
static bool start(Control *c,uint32_t now){if(c->mode!=STOPPED||!fresh(c,now))return false;c->mode=RUNNING;c->on=c->raw<=1000;return true;}
static void stop(Control *c){if(c->mode!=FAULT)c->mode=STOPPED;c->on=false;}
static bool reset(Control *c,uint32_t now,bool healthy){if(c->mode!=FAULT||!healthy||!fresh(c,now))return false;c->mode=STOPPED;c->on=false;return true;}
void run_demo(void)
{
    unsigned n=0;
    for(unsigned h=0;h<262144;++h){Control c={0};unsigned x=h;uint32_t now=UINT32_MAX-2;Mode mode=STOPPED;bool on=false,valid=false;uint32_t stamp=now;uint16_t raw=0;
        for(unsigned j=0;j<6;++j){unsigned op=x%8;x/=8;now+=op==6?5U:1U;bool trip=op==7;poll(&c,now,trip);
            if(trip||(mode==RUNNING&&(!valid||now-stamp>=5))){mode=FAULT;on=false;valid=false;}
            if(op<3){uint16_t v=(uint16_t)(op==0?500:op==1?2000:3500);sample(&c,(Sample){now,v,true},now);valid=true;stamp=now;raw=v;if(mode==RUNNING)on=v<=1000||(v<3000&&on);}
            else if(op==3){bool ok=mode==STOPPED&&valid&&now-stamp<5;CHECK(start(&c,now)==ok);if(ok){mode=RUNNING;on=raw<=1000;}}
            else if(op==4){stop(&c);if(mode!=FAULT)mode=STOPPED;on=false;}
            else if(op==5){bool ok=mode==FAULT&&valid&&now-stamp<5;CHECK(reset(&c,now,true)==ok);if(ok){mode=STOPPED;on=false;}}
            CHECK(c.mode==mode&&c.on==on&&c.valid==valid&&(!valid||(c.raw==raw&&c.stamp==stamp)));CHECK(!c.on||(c.mode==RUNNING&&fresh(&c,now)));++n;
        }
    }
    static StaticQueue_t qb;static uint8_t storage[4*sizeof(Sample)];QueueHandle_t q=xQueueCreateStatic(4,sizeof(Sample),storage,&qb);CHECK(q);Control c={0};Sample s={0,500,true};CHECK(xQueueSend(q,&s,0)==pdPASS);CHECK(xQueueReceive(q,&s,0)==pdPASS);sample(&c,s,0);CHECK(start(&c,0)&&c.on);poll(&c,5,false);CHECK(c.mode==FAULT&&!c.on);sample(&c,(Sample){5,500,true},5);CHECK(reset(&c,5,true)&&!c.on);CHECK(start(&c,5)&&c.on);sample(&c,(Sample){5,4096,true},5);CHECK(c.mode==FAULT&&!c.on);
    printf("%u control state checks; queue and recovery: PASS\n",n);
}

#include "module.h"
#include "demo.h"

typedef struct{uint32_t epoch;unsigned id;bool healthy;} Report;
typedef struct{uint32_t epoch,last;unsigned votes;bool locked;} Watch;
typedef bool(*Feed)(void *);
static bool report(Watch *w,Report r)
{
    if(w->locked||r.id>=3||r.epoch!=w->epoch)return false;
    if(!r.healthy){w->locked=true;return false;}
    unsigned bit=1U<<r.id;if(w->votes&bit)return false;
    w->votes|=bit;return true;
}
static bool poll(Watch *w,uint32_t now,bool loss,Feed feed,void *ctx)
{
    uint32_t age=now-w->last;
    if(loss||age>=10)w->locked=true;
    if(w->locked||age<3||w->votes!=7)return false;
    if(w->epoch==UINT32_MAX||!feed||!feed(ctx)){w->locked=true;return false;}
    w->last=now;++w->epoch;w->votes=0;return true;
}
typedef struct{unsigned calls;bool ok;} Mock;
static bool refresh(void *ctx){Mock *m=ctx;++m->calls;return m->ok;}
static void drain(Watch *w,QueueHandle_t q)
{
    Report r;for(unsigned i=0;i<4&&xQueueReceive(q,&r,0)==pdPASS;++i)(void)report(w,r);
}
void run_demo(void)
{
    unsigned checks=0;
    for(unsigned h=0;h<32768;++h){Watch w={1,UINT32_MAX-2,0,false};Mock m={0,true};unsigned x=h,mask=0,epoch=1;bool locked=false;uint32_t now=w.last,last=now;unsigned calls=0;
        for(unsigned j=0;j<5;++j){unsigned op=x%8;x/=8;
            if(op<3){bool ok=!locked&&!(mask&(1U<<op));CHECK(report(&w,(Report){epoch,op,true})==ok);if(ok)mask|=1U<<op;}
            else if(op==3){CHECK(!report(&w,(Report){epoch-1,0,true}));}
            else if(op==4){CHECK(!report(&w,(Report){epoch,1,false}));locked=true;}
            else {now+=op==5?3U:op==6?10U:0U;bool loss=op==7;locked=locked||loss||now-last>=10;bool ok=!locked&&now-last>=3&&mask==7;CHECK(poll(&w,now,loss,refresh,&m)==ok);if(ok){++epoch;mask=0;last=now;++calls;}}
            CHECK(w.epoch==epoch&&w.last==last&&w.votes==mask&&w.locked==locked&&m.calls==calls);++checks;
        }
    }
    static StaticQueue_t qb;static uint8_t storage[4*sizeof(Report)];QueueHandle_t q=xQueueCreateStatic(4,sizeof(Report),storage,&qb);CHECK(q);
    Watch w={1,0,0,false};Mock m={0,true};for(unsigned i=0;i<3;++i){Report r={1,i,true};CHECK(xQueueSend(q,&r,0)==pdPASS);}drain(&w,q);CHECK(!poll(&w,2,false,refresh,&m));CHECK(poll(&w,3,false,refresh,&m)&&w.epoch==2&&m.calls==1);CHECK(!poll(&w,4,true,refresh,&m)&&w.locked);
    w=(Watch){UINT32_MAX,0,7,false};CHECK(!poll(&w,3,false,refresh,&m)&&w.locked&&m.calls==1);
    w=(Watch){1,0,7,false};m.ok=false;CHECK(!poll(&w,3,false,refresh,&m)&&w.locked&&m.calls==2);
    printf("%u watchdog state checks; queue, loss and refresh failure: PASS\n",checks);
}

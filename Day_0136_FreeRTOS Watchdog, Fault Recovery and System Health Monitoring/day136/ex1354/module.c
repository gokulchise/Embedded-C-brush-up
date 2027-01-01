#include "module.h"
#include "demo.h"

typedef bool(*Feed)(void *);
typedef struct{bool locked;unsigned votes;} Watch;
static bool service(Watch *w,Feed feed,void *ctx)
{
    if(!w||!feed||w->locked||w->votes!=7)return false;
    if(!feed(ctx)){w->locked=true;return false;}
    w->votes=0;return true;
}
typedef struct{bool ok;unsigned calls;} Mock;
static bool refresh(void *ctx){Mock *m=ctx;++m->calls;return m->ok;}
void run_demo(void)
{
    unsigned n=0;for(unsigned v=0;v<8;++v)for(unsigned lock=0;lock<2;++lock)for(unsigned ok=0;ok<2;++ok){Watch w={lock!=0,v};Mock m={ok!=0,0};bool call=!lock&&v==7;CHECK(service(&w,refresh,&m)==(call&&ok));CHECK(m.calls==(unsigned)call);CHECK(w.locked==(lock||(call&&!ok)));CHECK(w.votes==(call&&ok?0:v));++n;}
    printf("%u watchdog refresh decisions: PASS\n",n);
}

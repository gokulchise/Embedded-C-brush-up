#include "module.h"
#include "demo.h"

typedef struct{uint32_t stamp,delay;unsigned exp;bool waiting;} Retry;
static void fail(Retry *r,uint32_t now){r->stamp=now;r->delay=UINT32_C(1)<<r->exp;if(r->exp<4)++r->exp;r->waiting=true;}
static bool due(const Retry *r,uint32_t now){return r->waiting&&now-r->stamp>=r->delay;}
static void success(Retry *r){*r=(Retry){0};}
void run_demo(void)
{
    Retry r={0};for(unsigned i=0;i<1000;++i){uint32_t t=UINT32_MAX-i;fail(&r,t);uint32_t d=UINT32_C(1)<<(i<4?i:4);CHECK(r.delay==d&&!due(&r,t+d-1)&&due(&r,t+d));}success(&r);CHECK(!due(&r,0));puts("1000 retry intervals; rollover: PASS");
}

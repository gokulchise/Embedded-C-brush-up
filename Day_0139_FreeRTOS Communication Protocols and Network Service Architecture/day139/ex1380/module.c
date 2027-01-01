#include "module.h"
#include "demo.h"

typedef struct {uint32_t stamp,delay;unsigned exp;bool waiting;} Retry;
static void fail(Retry *r,uint32_t now){r->stamp=now;r->delay=UINT32_C(1)<<r->exp;if(r->exp<4)++r->exp;r->waiting=true;}
static bool due(const Retry *r,uint32_t now){return r->waiting&&now-r->stamp>=r->delay;}
void run_demo(void){Retry r={0};unsigned n=0;for(unsigned i=0;i<1000;++i){if(i%9==0)r=(Retry){0};uint32_t stamp=UINT32_MAX-i;fail(&r,stamp);unsigned k=i%9;uint32_t expected=UINT32_C(1)<<(k<4?k:4);CHECK(r.delay==expected);CHECK(!due(&r,stamp+expected-1));CHECK(due(&r,stamp+expected));++n;}printf("%u reconnect intervals: PASS\n",n);}

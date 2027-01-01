#include "module.h"
#include "demo.h"

typedef enum {RUN,SLEEP,STOP} Mode;
typedef struct {unsigned leases;bool pending,clock_ok,fault;} Policy;
typedef struct {Mode mode;uint32_t ticks;} Plan;
static Plan plan(const Policy *p,uint32_t idle){
 if(p->fault||p->pending||idle<=1)return (Plan){RUN,0};
 uint32_t n=idle>101?100:idle-1;
 if(!p->leases&&p->clock_ok&&n>=8)return (Plan){STOP,n-2};
 return (Plan){SLEEP,n};
}
typedef bool (*Sleep)(void *,Mode,uint32_t,uint32_t *);
static bool execute(Policy *p,uint32_t idle,Sleep sleep,void *ctx,uint32_t *elapsed){
 Plan s=plan(p,idle);if(s.mode==RUN||!sleep||!elapsed)return false;
 uint32_t n=0;if(!sleep(ctx,s.mode,s.ticks,&n)||n>s.ticks){p->fault=true;return false;}
 *elapsed=n;return true;
}
typedef struct {uint32_t actual;bool ok;unsigned calls;} Mock;
static bool sleeping(void *ctx,Mode m,uint32_t max,uint32_t *out){Mock *b=ctx;CHECK(m!=RUN&&max>0);++b->calls;*out=b->actual;return b->ok;}

void run_demo(void)
{
unsigned cases=0;for(unsigned mask=0;mask<16;++mask)for(unsigned idle=0;idle<128;++idle)for(unsigned actual=0;actual<128;++actual){
 Policy p={mask&1,(mask&2)!=0,(mask&4)!=0,(mask&8)!=0};Policy old=p;Plan s=plan(&p,idle);
 bool run=old.fault||old.pending||idle<=1;unsigned cap=idle<=1?0:(idle-1<100?idle-1:100);bool stop=!run&&!old.leases&&old.clock_ok&&cap>=8;
 CHECK(s.mode==(run?RUN:stop?STOP:SLEEP));CHECK(s.ticks==(run?0U:stop?cap-2:cap));
 Mock m={actual,true,0};uint32_t elapsed=999;bool ok=!run&&actual<=s.ticks;CHECK(execute(&p,idle,sleeping,&m,&elapsed)==ok);CHECK(elapsed==(ok?actual:999U));CHECK(m.calls==(run?0U:1U));CHECK(p.fault==(old.fault||(!run&&!ok)));++cases;
}Policy p={0};Mock m={0,false,0};uint32_t elapsed=99;CHECK(!execute(&p,10,sleeping,&m,&elapsed)&&p.fault&&elapsed==99);printf("%u power policy cases; backend failure: PASS\n",cases);
}

#include "module.h"
#include "demo.h"

typedef enum {CLOSED,OPEN,PROBE} State;
typedef struct {State state;unsigned failures;uint32_t stamp;bool busy;} Breaker;
static bool begin(Breaker *b,uint32_t now){if(b->busy)return false;if(b->state==OPEN){if(now-b->stamp<5)return false;b->state=PROBE;}b->busy=true;return true;}
static bool finish(Breaker *b,uint32_t now,bool ok){if(!b->busy)return false;b->busy=false;if(ok){b->state=CLOSED;b->failures=0;}else if(b->state==PROBE||++b->failures>=3){b->state=OPEN;b->stamp=now;}return true;}

void run_demo(void)
{
unsigned cases=0;for(unsigned start=0;start<32;++start)for(unsigned wait=0;wait<16;++wait)for(unsigned ok=0;ok<2;++ok){Breaker b={0};uint32_t now=UINT32_MAX-start;for(unsigned i=0;i<3;++i){CHECK(begin(&b,now));CHECK(!begin(&b,now));CHECK(finish(&b,now,false));}CHECK(b.state==OPEN);CHECK(begin(&b,now+wait)==(wait>=5));if(wait>=5){CHECK(b.state==PROBE&&!begin(&b,now+wait));CHECK(finish(&b,now+wait,ok!=0));CHECK(b.state==(ok?CLOSED:OPEN));}else CHECK(!finish(&b,now+wait,true));++cases;}printf("%u breaker scenarios: PASS\n",cases);
}

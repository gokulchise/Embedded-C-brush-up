#include "module.h"
#include "demo.h"

typedef bool(*Action)(void *,unsigned);
typedef enum {OK,FAILED,UNCERTAIN} Result;
static Result transfer(Action f,void *ctx)
{
    if(!f(ctx,0))return UNCERTAIN;
    bool ok=f(ctx,1);if(!f(ctx,2))return UNCERTAIN;return ok?OK:FAILED;
}
typedef struct {unsigned failures,calls;} Mock;
static bool action(void *ctx,unsigned id){Mock *m=ctx;m->calls|=1U<<id;return !(m->failures&(1U<<id));}
void run_demo(void)
{
    for(unsigned f=0;f<8;++f){Mock m={f,0};Result r=transfer(action,&m);CHECK(r==((f&5U)?UNCERTAIN:(f&2U)?FAILED:OK));CHECK(m.calls==((f&1U)?1U:7U));}puts("8 SPI cleanup outcomes: PASS");
}

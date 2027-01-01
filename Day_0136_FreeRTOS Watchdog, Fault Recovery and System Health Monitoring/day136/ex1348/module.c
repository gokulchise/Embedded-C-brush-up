#include "module.h"
#include "demo.h"

typedef struct{uint32_t epoch;unsigned votes;} Epoch;
static bool vote(Epoch *e,unsigned id,uint32_t epoch)
{
    if(!e||id>=3||epoch!=e->epoch||(e->votes&(1U<<id)))return false;
    e->votes|=1U<<id;return true;
}
static bool next(Epoch *e){if(e->epoch==UINT32_MAX)return false;++e->epoch;e->votes=0;return true;}
void run_demo(void)
{
    Epoch e={1,0};for(unsigned i=0;i<1000;++i){for(unsigned j=0;j<3;++j){CHECK(!vote(&e,j,e.epoch-1));CHECK(vote(&e,j,e.epoch));CHECK(!vote(&e,j,e.epoch));}CHECK(e.votes==7&&next(&e)&&e.votes==0);}
    e.epoch=UINT32_MAX;CHECK(!next(&e));puts("1000 health epochs; stale and duplicate rejection: PASS");
}

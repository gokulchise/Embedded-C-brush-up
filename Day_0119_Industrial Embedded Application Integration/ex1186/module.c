#include "module.h"
#include <string.h>

static bool fresh(const Tank *t,uint32_t now)
{
    return t->valid && now-t->stamp<5U;
}
static void trip_state(Tank *t)
{
    t->state=FAULT; t->pump=false;
}
static void update(Tank *t)
{
    if(t->state!=RUNNING) t->pump=false;
    else if(t->level<=1000) t->pump=true;
    else if(t->level>=3000) t->pump=false;
}
bool observe(Tank *t,uint32_t now,bool valid,uint16_t level,bool trip)
{
    if(!t) return false;
    if(!valid || level>4095 || trip) { t->valid=false; trip_state(t); return false; }
    if(t->state==RUNNING && !fresh(t,now)) trip_state(t);
    t->valid=true; t->stamp=now; t->level=level; update(t); return true;
}
bool start(Tank *t,uint32_t now)
{
    if(!t || t->state!=STOPPED || !fresh(t,now)) return false;
    t->state=RUNNING; update(t); return true;
}
void stop(Tank *t)
{
    if(t) { if(t->state!=FAULT) t->state=STOPPED; t->pump=false; }
}
bool reset(Tank *t,uint32_t now)
{
    if(!t || t->state!=FAULT || !fresh(t,now)) return false;
    t->state=STOPPED; t->pump=false; return true;
}
void service(Tank *t,uint32_t now)
{
    if(t && t->state==RUNNING && !fresh(t,now)) trip_state(t);
}

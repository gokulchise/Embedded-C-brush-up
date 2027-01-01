#include "module.h"

bool request(Service *s,uint32_t now)
{
    if (!s || !s->bus.begin || !s->bus.poll || !s->bus.cancel || s->state==WAITING) return false;
    if (!s->bus.begin(s->bus.ctx)) { s->state=ERROR; return false; }
    s->stamp=now; s->state=WAITING; return true;
}
State step(Service *s,uint32_t now)
{
    if(s->state!=WAITING) return s->state;
    if(now-s->stamp>=5U) { s->bus.cancel(s->bus.ctx); s->state=TIMEOUT; return s->state; }
    uint16_t v=0; BusResult r=s->bus.poll(s->bus.ctx,&v);
    if(r==BUS_OK && v<=4095) { s->raw=v; s->valid=true; s->state=COMPLETE; }
    else if(r!=BUS_WAIT) s->state=ERROR;
    return s->state;
}

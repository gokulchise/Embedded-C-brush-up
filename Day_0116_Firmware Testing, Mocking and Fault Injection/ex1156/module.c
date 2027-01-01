#include "module.h"
#include <string.h>

Result step(Service *s,uint32_t now,Read f,void *ctx)
{
    if(s->locked) return LOCKED;
    if(now-s->last<2U) return IDLE;
    s->last=now;
    uint16_t v=0;
    if(!f || !f(ctx,&v) || v>4095U) {
        if(++s->failures==3U) s->locked=true;
        return ERROR;
    }
    s->value=v; s->stamp=now; s->valid=true; s->failures=0;
    return OK;
}
bool latest(const Service *s,uint32_t now,uint16_t *out)
{
    if(!s || !out || s->locked || !s->valid || now-s->stamp>=6U) return false;
    *out=s->value;
    return true;
}
void reset(Service *s,uint32_t now)
{
    *s=(Service){.last=now};
}

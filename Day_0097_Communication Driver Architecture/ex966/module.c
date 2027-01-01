#include "module.h"
#include <string.h>
#include <limits.h>

bool request(Link *s,uint32_t now)
{
    if(!s||!s->bus.begin||!s->bus.poll||!s->bus.cancel||s->state==WAITING||s->state==QUARANTINE||s->token==UINT32_MAX)return false;
    ++s->token;
    if(!s->bus.begin(s->bus.ctx,s->token)){s->state=FAILED;return false;}
    s->stamp=now;s->state=WAITING;return true;
}
State step(Link *s,uint32_t now)
{
    if(s->state!=WAITING)return s->state;
    if(now-s->stamp>=5U){s->state=s->bus.cancel(s->bus.ctx,s->token)?TIMEOUT:QUARANTINE;return s->state;}
    uint32_t token=0;uint16_t v=0;
    BusResult r=s->bus.poll(s->bus.ctx,&token,&v);
    if(r==BUS_WAIT||token!=s->token)return WAITING;
    if(r==BUS_OK){s->value=v;s->valid=true;s->state=DONE;}
    else s->state=FAILED;
    return s->state;
}

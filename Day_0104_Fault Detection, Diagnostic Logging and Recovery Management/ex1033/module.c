#include "module.h"
#include <string.h>

void start(Recovery *r,uint32_t now){*r=(Recovery){now,2,0,WAITING};}
State step(Recovery *r,uint32_t now,Attempt f,void *ctx)
{
    if(r->state!=WAITING||now-r->stamp<r->delay)return r->state;
    ++r->attempts;
    if(f&&f(ctx))r->state=RECOVERED;
    else if(r->attempts==3)r->state=LOCKED;
    else {r->stamp=now;r->delay*=2;}
    return r->state;
}

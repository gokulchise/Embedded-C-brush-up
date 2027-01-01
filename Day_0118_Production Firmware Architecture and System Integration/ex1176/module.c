#include "module.h"
#include <string.h>

bool start(Controller *c)
{
    if(!c || c->state!=STOPPED) return false;
    c->state=RUNNING; c->valid=false; c->alarm=false; return true;
}
void stop(Controller *c)
{
    if(!c) return;
    if(c->state!=FAULT) c->state=STOPPED;
    c->valid=false; c->alarm=false;
}
bool reset(Controller *c,bool healthy)
{
    if(!c || c->state!=FAULT || !healthy) return false;
    c->state=STOPPED; c->valid=false; c->alarm=false; return true;
}
bool sample(Controller *c,bool valid,uint16_t raw)
{
    if(!c || c->state!=RUNNING) return false;
    if(!valid || raw>4095) {
        c->state=FAULT; c->valid=false; c->alarm=false;
        if(c->count<UINT32_MAX) ++c->count;
        return false;
    }
    c->raw=raw; c->valid=true;
    if(raw>=3000) c->alarm=true;
    else if(raw<=2500) c->alarm=false;
    return true;
}
bool telemetry(const Controller *c,uint8_t out[4])
{
    if(!c || !out || c->state!=RUNNING || !c->valid) return false;
    out[0]=(uint8_t)(c->raw>>8); out[1]=(uint8_t)c->raw;
    out[2]=(uint8_t)c->alarm; out[3]=(uint8_t)(out[0]^out[1]^out[2]); return true;
}

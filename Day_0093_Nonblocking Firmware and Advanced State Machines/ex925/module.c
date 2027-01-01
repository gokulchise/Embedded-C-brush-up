#include "module.h"

bool submit(Controller *c, unsigned setpoint)
{
    if(setpoint>100) return false;
    if(c->busy) { c->deferred=setpoint; c->pending=true; }
    else { c->active=setpoint; c->busy=true; }
    return true;
}
bool complete(Controller *c)
{
    if(!c->busy) return false;
    if(c->pending) { c->active=c->deferred; c->pending=false; }
    else c->busy=false;
    return true;
}

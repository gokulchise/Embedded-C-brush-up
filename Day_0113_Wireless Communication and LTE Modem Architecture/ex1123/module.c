#include "module.h"
#include <string.h>
#include <stdio.h>

bool start(Cmd *c,uint32_t now)
{
    if(c->state!=IDLE && c->state!=DONE) return false;
    c->state=WAIT; c->stamp=now; return true;
}
State poll(Cmd *c,uint32_t now,bool final_ok)
{
    if(c->state==WAIT){
        if(now-c->stamp>=5U) c->state=QUARANTINE;
        else if(final_ok) c->state=DONE;
    }
    return c->state;
}
bool resync(Cmd *c,bool verified)
{
    if(c->state!=QUARANTINE||!verified) return false;
    c->state=IDLE; return true;
}

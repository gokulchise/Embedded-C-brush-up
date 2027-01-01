#include "module.h"
#include <string.h>
#include <limits.h>

bool start(Port *p, uint32_t now)
{
    if(p->state!=IDLE) return false;
    *p=(Port){SEND,now,true}; return true;
}
State step(Port *p, uint32_t now, bool tc)
{
    if(p->state==SEND){
        if(now-p->stamp>=5U){p->de=false;p->state=FAULT;}
        else if(tc){p->stamp=now;p->state=HOLD;}
    }else if(p->state==HOLD && now-p->stamp>=2U){p->de=false;p->state=IDLE;}
    return p->state;
}

#include "module.h"
#include <string.h>
bool start(Client *c,uint32_t now,uint8_t unit,uint8_t fn)
{
    if(!c||c->state==WAIT||!unit||unit>247||!fn||fn>=128)return false;
    *c=(Client)
    {
        WAIT,now,unit,fn
    } ;
    return true;
}
State poll(Client *c,uint32_t now,bool rx,uint8_t unit,uint8_t fn)
{
    if(c->state==WAIT)
    {
        if(now-c->stamp>=10U)c->state=TIMEOUT;
        else if(rx&&unit==c->unit&&(fn==c->fn||fn==(uint8_t)(c->fn|128U)))c->state=DONE;
    }
    return c->state;
}

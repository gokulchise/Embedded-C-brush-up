#include "module.h"
bool edge(Capture *c,uint32_t now,uint32_t *delta)
{
    if(!delta)return false;
    bool v=c->valid;
    if(v)*delta=now-c->stamp;
    c->stamp=now;
    c->valid=true;
    return v;
}

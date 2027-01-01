#include "module.h"

bool arm(Timers *t,unsigned id,uint32_t now,uint32_t duration)
{
    if(id>=4 || !duration || duration>INT32_MAX) return false;
    t->stamp[id]=now; t->duration[id]=duration; t->active|=1U<<id; return true;
}
bool cancel(Timers *t,unsigned id)
{
    if(id>=4) return false;
    t->active&=~(1U<<id); return true;
}
unsigned poll(Timers *t,uint32_t now)
{
    unsigned expired=0;
    for(unsigned i=0;i<4;++i) if((t->active&(1U<<i)) && now-t->stamp[i]>=t->duration[i]) expired|=1U<<i;
    t->active&=~expired; return expired;
}

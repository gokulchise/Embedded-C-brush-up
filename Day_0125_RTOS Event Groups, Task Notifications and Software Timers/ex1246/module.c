#include "module.h"
#include <string.h>
bool arm(Service *s,unsigned id,uint32_t now,uint32_t period,bool repeat)
{
    if(!s||id>=3||!period||period>INT32_MAX)return false;
    Timer *t=&s->timer[id];
    t->phase=now;
    t->period=period;
    t->active=true;
    t->repeat=repeat;
    return true;
}
void cancel(Service *s,unsigned id)
{
    if(s&&id<3)s->timer[id].active=false;
}
void poll(Service *s,uint32_t now)
{
    if(!s)return;
    for(unsigned i=0;i<3;++i)
    {
        Timer *t=&s->timer[i];
        if(!t->active)continue;
        uint32_t n=(now-t->phase)/t->period;
        if(!n)continue;
        if(t->repeat)t->phase+=n*t->period;
        else
        {
            n=1;
            t->active=false;
        }
        t->count=n>UINT32_MAX-t->count?UINT32_MAX:t->count+n;
    }
}
uint32_t take(Service *s,unsigned id)
{
    if(!s||id>=3)return 0;
    uint32_t n=s->timer[id].count;
    s->timer[id].count=0;
    return n;
}

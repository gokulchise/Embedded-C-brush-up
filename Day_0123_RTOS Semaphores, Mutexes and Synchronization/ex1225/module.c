#include "module.h"
#include <string.h>
Result begin(Sem *s,uint32_t now,uint32_t duration)
{
    if(!s||s->waiting||duration>INT32_MAX)return INVALID;
    if(s->credit)
    {
        s->credit=false;
        return ACQUIRED;
    }
    if(!duration)return TIMEOUT;
    s->waiting=true;
    s->stamp=now;
    s->duration=duration;
    return WAIT;
}
Result poll(Sem *s,uint32_t now)
{
    if(!s||!s->waiting)return INVALID;
    if(now-s->stamp>=s->duration)
    {
        s->waiting=false;
        return TIMEOUT;
    }
    if(s->credit)
    {
        s->waiting=false;
        s->credit=false;
        return ACQUIRED;
    }
    return WAIT;
}
void give(Sem *s)
{
    if(s)s->credit=true;
}

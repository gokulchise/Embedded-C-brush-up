#include "module.h"
#include <string.h>

bool input(Supervisor *s,unsigned id,bool on,uint32_t tick)
{
    if(!s||id>=N)return false;
    unsigned bit=1U<<id;
    if(!on){s->active&=~bit;return true;}
    if(!(s->active&bit))
    {
        Event e={id,tick};
        if(s->count[id]<UINT8_MAX)++s->count[id];
        if(!s->first_valid){s->first=e;s->first_valid=true;}
        if(s->n==CAP)
        {
            s->log[s->head]=e;s->head=(s->head+1U)%CAP;
            if(s->lost<UINT32_MAX)++s->lost;
        }
        else {s->log[(s->head+s->n)%CAP]=e;++s->n;}
    }
    s->active|=bit;
    if(id==2)s->locked=true;
    return true;
}
bool authorize_reset(Supervisor *s,bool authorized)
{
    if(!s||!authorized||s->active)return false;
    s->locked=false;s->first_valid=false;return true;
}
bool permitted(const Supervisor *s){return s&&!s->locked&&!(s->active&4U);}
bool log_read(const Supervisor *s,unsigned i,Event *out)
{
    if(!s||!out||i>=s->n)return false;
    *out=s->log[(s->head+i)%CAP];return true;
}

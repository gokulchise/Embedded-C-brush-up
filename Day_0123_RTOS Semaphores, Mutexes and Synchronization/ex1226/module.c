#include "module.h"
#include <string.h>
Result lock(Mutex *m,unsigned id)
{
    if(!m||id>=3||m->owner==id+1||(m->wait&(1U<<id)))return REJECTED;
    if(!m->owner)
    {
        m->owner=id+1;
        return ACQUIRED;
    }
    m->wait|=1U<<id;
    return WAITING;
}
bool unlock(Mutex *m,unsigned id)
{
    if(!m||id>=3||m->owner!=id+1)return false;
    m->owner=0;
    for(unsigned i=0;i<3;++i)if(m->wait&(1U<<i))
    {
        m->wait&=~(1U<<i);
        m->owner=i+1;
        break;
    }
    return true;
}
bool cancel(Mutex *m,unsigned id)
{
    if(!m||id>=3||!(m->wait&(1U<<id)))return false;
    m->wait&=~(1U<<id);
    return true;
}
int priority(const Mutex *m)
{
    if(!m||!m->owner)return -1;
    for(unsigned i=0;i<m->owner-1;++i)if(m->wait&(1U<<i))return (int)i;
    return (int)m->owner-1;
}

#include "module.h"
#include <string.h>
static bool owns(const Pool *p,Token t)
{
    return p&&t.id<3&&p->slots[t.id].state==OWNED&&p->slots[t.id].gen==t.gen;
}
bool take(Pool *p,Token *out)
{
    if(!p||!out)return false;
    for(unsigned i=0;i<3;++i)
    {
        Slot *s=&p->slots[i];
        if(s->state!=FREE||s->gen==UINT32_MAX)continue;
        s->low=UINT32_C(0xA55AA55A);
        s->high=UINT32_C(0x5AA55AA5);
        memset(s->stack,0xA5,sizeof s->stack);
        s->state=OWNED;
        *out=(Token)
        {
            i,++s->gen
        };
        return true;
    }
    return false;
}
bool audit(Pool *p,Token t)
{
    if(!owns(p,t))return false;
    Slot *s=&p->slots[t.id];
    if(s->low!=UINT32_C(0xA55AA55A)||s->high!=UINT32_C(0x5AA55AA5))
    {
        s->state=QUARANTINED;
        return false;
    }
    return true;
}
bool release(Pool *p,Token t)
{
    if(!audit(p,t))return false;
    Slot *s=&p->slots[t.id];
    memset(s->stack,0,sizeof s->stack);
    s->state=FREE;
    return true;
}

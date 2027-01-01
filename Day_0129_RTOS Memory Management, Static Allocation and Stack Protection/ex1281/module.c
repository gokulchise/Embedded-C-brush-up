#include "module.h"
#include <string.h>
bool take(Pool *p,Token *t)
{
    if(!p||!t)return false;
    for(unsigned i=0;i<4;++i)
    {
        if(!(p->used&(1U<<i))&&p->gen[i]!=UINT32_MAX)
        {
            p->used|=1U<<i;
            *t=(Token)
            {
                i,++p->gen[i]
            };
            return true;
        }
    }
    return false;
}
bool release(Pool *p,Token t)
{
    if(!p||t.id>=4||!(p->used&(1U<<t.id))||p->gen[t.id]!=t.gen)return false;
    p->used&=~(1U<<t.id);
    return true;
}

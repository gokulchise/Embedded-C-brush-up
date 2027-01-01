#include "module.h"
#include <string.h>

bool take(Pool *p,unsigned *id)
{
    if(!p || !id) return false;
    for(unsigned i=0;i<8;++i) {
        if(!(p->used&(1U<<i))) {
            p->used=(uint8_t)(p->used|(1U<<i));
            memset(p->data[i],0,16);
            *id=i; return true;
        }
    }
    return false;
}
bool release(Pool *p,unsigned id)
{
    if(!p || id>=8 || !(p->used&(1U<<id))) return false;
    p->used=(uint8_t)(p->used&~(1U<<id)); return true;
}

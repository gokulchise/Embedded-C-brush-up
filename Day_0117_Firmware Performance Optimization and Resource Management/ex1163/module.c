#include "module.h"
#include <string.h>

bool post(Work *w,unsigned id)
{
    if(!w || id>=4) return false;
    w->pending|=1U<<id; return true;
}
bool claim(Work *w,unsigned *id)
{
    if(!w || !id) return false;
    for(unsigned k=0;k<4;++k) {
        unsigned i=(w->next+k)%4U;
        if(w->pending&(1U<<i)) { w->pending&=~(1U<<i); w->next=(i+1)%4U; *id=i; return true; }
    }
    return false;
}

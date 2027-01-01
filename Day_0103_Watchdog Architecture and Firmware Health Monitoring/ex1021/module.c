#include "module.h"
#include <string.h>

bool mark(Monitor *m,unsigned id,uint32_t now)
{
    if (!m || id>=4) return false;
    m->stamp[id]=now; m->seen|=1U<<id; return true;
}
unsigned stale(const Monitor *m,uint32_t now)
{
    static const uint32_t limit[4]={2,4,6,8};
    unsigned mask=0;
    for(unsigned i=0;i<4;++i)
        if (!(m->seen&(1U<<i)) || now-m->stamp[i]>=limit[i]) mask|=1U<<i;
    return mask;
}

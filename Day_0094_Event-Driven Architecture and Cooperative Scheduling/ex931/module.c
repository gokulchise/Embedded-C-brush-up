#include "module.h"

uint32_t due(Periodic *p,uint32_t now)
{
    if(!p->period) return 0;
    uint32_t n=(now-p->last)/p->period;
    p->last+=n*p->period; return n;
}

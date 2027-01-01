#include "module.h"
#include <string.h>
bool transition(Residency *r,uint32_t now,unsigned mode)
{
    if(!r||mode>=3||r->mode>=3)return false;
    uint32_t dt=now-r->stamp;
    uint64_t *v=&r->total[r->mode];
    *v=dt>UINT64_MAX-*v?UINT64_MAX:*v+dt;
    r->stamp=now;
    r->mode=mode;
    return true;
}

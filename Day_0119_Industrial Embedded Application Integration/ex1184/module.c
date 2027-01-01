#include "module.h"
#include <string.h>

bool add(Average *a,uint16_t v,uint32_t ms)
{
    if(!a || v>4095 || !ms || ms>1000 || ms>UINT32_MAX-a->ms) return false;
    uint64_t part=(uint64_t)v*ms;
    if(part>UINT64_MAX-a->sum) return false;
    a->sum+=part; a->ms+=ms; return true;
}
bool mean(const Average *a,uint16_t *out)
{
    if(!a || !out || !a->ms || a->sum>(uint64_t)4095*a->ms) return false;
    *out=(uint16_t)((a->sum+a->ms/2U)/a->ms); return true;
}

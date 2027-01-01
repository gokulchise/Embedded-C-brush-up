#include "module.h"
#include <string.h>
bool demand(uint32_t l,uint32_t c,uint32_t d,uint32_t t,uint32_t *out)
{
    if(!out||!c||c>d||d>t)return false;
    uint64_t v=l<d?0:((uint64_t)((l-d)/t)+1U)*c;
    if(v>UINT32_MAX)return false;
    *out=(uint32_t)v;
    return true;
}

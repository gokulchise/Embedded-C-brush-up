#include "module.h"
#include <string.h>

bool record(Stats *s,uint32_t start,uint32_t end,uint32_t budget)
{
    uint32_t d=end-start;
    if(d>s->max) s->max=d;
    if(d>budget && s->overruns<UINT32_MAX) ++s->overruns;
    return d<=budget;
}

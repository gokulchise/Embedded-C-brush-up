#include "module.h"
#include <string.h>

bool request(Limiter *l,uint32_t now)
{
    uint32_t k=(now-l->stamp)/5U;
    l->stamp+=k*5U;
    if(k>=4U-l->tokens) l->tokens=4;
    else l->tokens+=(unsigned)k;
    if(!l->tokens) return false;
    --l->tokens;
    return true;
}

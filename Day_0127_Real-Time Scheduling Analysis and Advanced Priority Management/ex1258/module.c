#include "module.h"
#include <string.h>
bool interference(uint32_t w,uint32_t p,uint32_t c,uint32_t *out)
{
    if(!p||!c||c>p||!out)return false;
    uint64_t jobs=w/p+(w%p!=0);
    uint64_t v=jobs*c;
    if(v>UINT32_MAX)return false;
    *out=(uint32_t)v;
    return true;
}

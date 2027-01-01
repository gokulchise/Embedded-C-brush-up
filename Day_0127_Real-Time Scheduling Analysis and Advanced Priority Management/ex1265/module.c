#include "module.h"
#include <string.h>
bool jitter(uint32_t w,uint32_t j,uint32_t t,uint32_t c,uint64_t *out)
{
    if(!out||!w||!c||c>t)return false;
    uint64_t a=(uint64_t)w+j;
    *out=(a/t+(a%t!=0))*c;
    return true;
}

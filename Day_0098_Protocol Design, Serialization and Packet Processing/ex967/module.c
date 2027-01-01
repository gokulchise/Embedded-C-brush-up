#include "module.h"
#include <string.h>
#include <limits.h>

bool put_u32(uint8_t *a,size_t n,uint32_t v)
{
    if(!a||n<4)return false;
    for(unsigned i=0;i<4;++i)a[i]=(uint8_t)(v>>(24U-8U*i));
    return true;
}
bool get_u32(const uint8_t *a,size_t n,uint32_t *out)
{
    if(!a||!out||n<4)return false;
    uint32_t v=0;
    for(unsigned i=0;i<4;++i)v=(v<<8)|a[i];
    *out=v;return true;
}

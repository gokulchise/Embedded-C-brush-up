#include "module.h"

bool program(uint8_t f[8],size_t pos,const uint8_t *a,size_t n)
{
    if (!f || (!a && n) || pos>8 || n>8-pos) return false;
    for (size_t i=0;i<n;++i) if ((f[pos+i]&a[i])!=a[i]) return false;
    for (size_t i=0;i<n;++i) f[pos+i]&=a[i];
    return true;
}

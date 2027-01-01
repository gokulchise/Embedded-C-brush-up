#include "module.h"
#include <string.h>

bool parse(const char *a,size_t n,uint16_t *out)
{
    if (!a || !out || !n || n>5 || (n>1 && a[0]=='0'))
        return false;
    uint32_t v=0;
    for(size_t i=0;i<n;++i) {
        if(a[i]<'0' || a[i]>'9') return false;
        v=v*10U+(uint32_t)(a[i]-'0');
        if(v>UINT16_MAX) return false;
    }
    *out=(uint16_t)v;
    return true;
}

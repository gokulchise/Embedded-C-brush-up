#include "module.h"
#include <string.h>

bool stats(const int16_t *a,size_t n,Stats *out)
{
    if(!a || !out || !n || n>16) return false;
    Stats s={a[0],a[0],0};
    for(size_t i=0;i<n;++i) {
        if(a[i]<s.min) s.min=a[i];
        if(a[i]>s.max) s.max=a[i];
        s.sum+=a[i];
    }
    *out=s;
    return true;
}

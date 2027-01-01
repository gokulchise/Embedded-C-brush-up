#include "module.h"
#include <string.h>

bool decode(const uint8_t *a,size_t n,const uint8_t *tag,size_t m,Verify f,void *ctx,uint8_t *out)
{
    if(!a || n!=3 || !tag || m!=16 || !f || !out || a[0]!=1 || a[1]!=2 || a[2]>100)
        return false;
    if(!f(ctx,a,n,tag,m)) return false;
    *out=a[2];
    return true;
}

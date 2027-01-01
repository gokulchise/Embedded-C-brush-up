#include "module.h"
#include <string.h>

bool decode(const uint8_t *a,size_t n,uint8_t *out)
{
    if(!a || !out || n!=4 || a[0]!=0xA5 || a[1]!=1 || (a[0]^a[1]^a[2])!=a[3]) return false;
    *out=a[2];
    return true;
}

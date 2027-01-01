#include "module.h"
#include <string.h>

bool decode(const uint8_t *a,size_t n,Command *out)
{
    if(!a || !out || n!=4 || a[0]!=1 || a[1]<1 || a[1]>3 || (a[1]==1?a[2]>100:a[2]!=0) || (a[0]^a[1]^a[2]^a[3])) return false;
    *out=(Command){a[1],a[2]}; return true;
}

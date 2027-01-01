#include "module.h"
#include <string.h>

bool equal16(const uint8_t a[16],const uint8_t b[16])
{
    if(!a || !b) return false;
    unsigned diff=0;
    for(size_t i=0;i<16;++i)
        diff |= (unsigned)(a[i]^b[i]);
    return diff==0;
}

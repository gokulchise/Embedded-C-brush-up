#include "module.h"
#include <string.h>

bool equal_digest(const uint8_t a[32],const uint8_t b[32])
{
    if(!a || !b)return false;
    unsigned d=0;for(size_t i=0;i<32;++i)d|=(unsigned)(a[i]^b[i]);return d==0;
}

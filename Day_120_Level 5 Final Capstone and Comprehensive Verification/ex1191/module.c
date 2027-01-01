#include "module.h"
#include <string.h>

bool encode(unsigned mode,unsigned faults,uint32_t count,uint8_t out[7])
{
    if(!out || mode>2 || faults>15) return false;
    out[0]=(uint8_t)mode; out[1]=(uint8_t)faults;
    for(unsigned i=0;i<4;++i) out[2+i]=(uint8_t)(count>>(24U-8U*i));
    out[6]=0; for(unsigned i=0;i<6;++i) out[6]^=out[i]; return true;
}

#include "module.h"
#include <string.h>

bool encode(Reading r,uint8_t out[8])
{
    if(!out || r.raw>4095) return false;
    out[0]=(uint8_t)(r.raw>>8); out[1]=(uint8_t)r.raw; out[2]=(uint8_t)r.alarm;
    for(unsigned i=0;i<4;++i) out[3+i]=(uint8_t)(r.tick>>(24U-8U*i));
    out[7]=0; for(unsigned i=0;i<7;++i) out[7]^=out[i]; return true;
}

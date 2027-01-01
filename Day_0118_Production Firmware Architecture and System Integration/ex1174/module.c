#include "module.h"
#include <string.h>

bool encode(uint16_t raw,uint8_t out[5])
{
    if(!out || raw>4095) return false;
    uint16_t mv=(uint16_t)(((uint32_t)raw*3300U+2047U)/4095U);
    uint8_t a[5]={ (uint8_t)(raw>>8),(uint8_t)raw,(uint8_t)(mv>>8),(uint8_t)mv,0 };
    for(unsigned i=0;i<4;++i) a[4]^=a[i];
    memcpy(out,a,sizeof a); return true;
}

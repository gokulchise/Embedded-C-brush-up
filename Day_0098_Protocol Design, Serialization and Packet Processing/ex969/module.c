#include "module.h"
#include <string.h>
#include <limits.h>

uint16_t crc_update(uint16_t crc,const uint8_t *a,size_t n)
{
    for(size_t i=0;i<n;++i){crc=(uint16_t)(crc^((uint16_t)a[i]<<8));for(unsigned j=0;j<8;++j)crc=(uint16_t)(((uint32_t)crc<<1)^((crc&0x8000U)?0x1021U:0U));}
    return crc;
}

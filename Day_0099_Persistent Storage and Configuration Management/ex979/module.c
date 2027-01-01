#include "module.h"

uint16_t crc16(const uint8_t *a, size_t n)
{
    uint16_t c=0xFFFFU;
    for (size_t i=0;i<n;++i) {
        c=(uint16_t)(c ^ ((uint32_t)a[i]<<8));
        for (unsigned j=0;j<8;++j)
            c=(uint16_t)(((uint32_t)c<<1)^((c&0x8000U)?0x1021U:0U));
    }
    return c;
}
void encode(uint16_t v,uint8_t out[4])
{
    out[0]=(uint8_t)(v>>8); out[1]=(uint8_t)v;
    uint16_t c=crc16(out,2); out[2]=(uint8_t)(c>>8); out[3]=(uint8_t)c;
}
bool decode(const uint8_t a[4],uint16_t *out)
{
    if (!out || crc16(a,2)!=(uint16_t)(((unsigned)a[2]<<8)|a[3])) return false;
    *out=(uint16_t)(((unsigned)a[0]<<8)|a[1]); return true;
}

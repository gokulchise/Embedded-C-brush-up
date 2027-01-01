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
void make(uint16_t v,uint8_t a[5])
{
    a[0]=(uint8_t)(v>>8); a[1]=(uint8_t)v;
    uint16_t c=crc16(a,2); a[2]=(uint8_t)(c>>8); a[3]=(uint8_t)c; a[4]=0xA5;
}
bool recover(const uint8_t a[5],uint16_t *out)
{
    if (!out || a[4]!=0xA5 || crc16(a,2)!=(uint16_t)(((unsigned)a[2]<<8)|a[3])) return false;
    *out=(uint16_t)(((unsigned)a[0]<<8)|a[1]); return true;
}

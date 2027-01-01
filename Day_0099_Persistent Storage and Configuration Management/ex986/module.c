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
static bool valid(Config c) { return c.threshold<=4095 && c.period>0 && c.period<=1000; }
bool encode(Config c,uint8_t out[7])
{
    if (!out || !valid(c)) return false;
    out[0]=1; out[1]=(uint8_t)(c.threshold>>8); out[2]=(uint8_t)c.threshold;
    out[3]=(uint8_t)(c.period>>8); out[4]=(uint8_t)c.period;
    uint16_t check=crc16(out,5); out[5]=(uint8_t)(check>>8); out[6]=(uint8_t)check;
    return true;
}
bool restore(const uint8_t *a,size_t n,Config *out)
{
    if (!a || !out || n!=7 || a[0]!=1 || crc16(a,5)!=(uint16_t)(((unsigned)a[5]<<8)|a[6])) return false;
    Config c={(uint16_t)(((unsigned)a[1]<<8)|a[2]),(uint16_t)(((unsigned)a[3]<<8)|a[4])};
    if (!valid(c)) return false;
    *out=c; return true;
}

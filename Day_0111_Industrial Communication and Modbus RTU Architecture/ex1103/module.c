#include "module.h"
#include <string.h>
uint16_t crc(const uint8_t *a, size_t n)
{
    uint16_t c=0xFFFF;
    for(size_t i=0;i<n;i++)
    {
        c ^= a[i];
        for(unsigned j=0;j<8;j++) c=(uint16_t)((c>>1)^((c&1U)?0xA001U:0U));
    }
    return c;
}
bool exception(uint8_t unit,uint8_t fn,uint8_t code,uint8_t out[5])
{
    if(!out||!unit||unit>247||!fn||fn>=128||code<1||code>4)return false;
    out[0]=unit;
    out[1]=(uint8_t)(fn|128U);
    out[2]=code;
    uint16_t c=crc(out,3);
    out[3]=(uint8_t)c;
    out[4]=(uint8_t)(c>>8);
    return true;
}

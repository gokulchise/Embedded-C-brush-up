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
bool build(unsigned unit,uint16_t addr,unsigned qty,uint8_t out[8])
{
    if(!out||!unit||unit>247||!qty||qty>125||qty>65536U-addr) return false;
    uint8_t a[8]=
    {
        (uint8_t)unit,3,(uint8_t)(addr>>8),(uint8_t)addr,(uint8_t)(qty>>8),(uint8_t)qty,0,0
    } ;
    uint16_t c=crc(a,6);
    a[6]=(uint8_t)c;
    a[7]=(uint8_t)(c>>8);
    memcpy(out,a,8);
    return true;
}

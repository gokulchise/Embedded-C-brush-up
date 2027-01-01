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
bool decode(const uint8_t *a,size_t n,uint8_t unit,unsigned qty,uint16_t *out)
{
    if(!a||!out||!unit||unit>247||!qty||qty>4||n!=5U+2U*qty||a[0]!=unit||a[1]!=3||a[2]!=2U*qty) return false;
    if(crc(a,n-2)!=(uint16_t)((unsigned)a[n-2]|((unsigned)a[n-1]<<8)))return false;
    for(unsigned i=0;i<qty;i++)out[i]=(uint16_t)(((unsigned)a[3+2*i]<<8)|a[4+2*i]);
    return true;
}

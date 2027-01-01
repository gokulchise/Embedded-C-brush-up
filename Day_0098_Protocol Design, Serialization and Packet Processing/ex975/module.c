#include "module.h"
#include <string.h>
#include <limits.h>

static uint16_t crc(const uint8_t *a,size_t n)
{
    uint16_t c=0xFFFF;for(size_t i=0;i<n;++i){c=(uint16_t)(c^((uint16_t)a[i]<<8));for(unsigned j=0;j<8;++j)c=(uint16_t)(((uint32_t)c<<1)^((c&0x8000U)?0x1021U:0U));}return c;
}
bool encode(Reading r,uint8_t *out,size_t cap)
{
    if(!out||cap<SIZE||r.id>=4||r.raw>4095)return false;
    uint8_t a[SIZE]={1,r.id,r.seq,(uint8_t)(r.raw>>8),(uint8_t)r.raw,0,0};
    uint16_t c=crc(a,5);a[5]=(uint8_t)(c>>8);a[6]=(uint8_t)c;memcpy(out,a,SIZE);return true;
}
bool decode(const uint8_t *a,size_t n,Reading *out)
{
    if(!a||!out||n!=SIZE||a[0]!=1||a[1]>=4)return false;
    uint16_t v=(uint16_t)(((uint16_t)a[3]<<8)|a[4]);uint16_t c=(uint16_t)(((uint16_t)a[5]<<8)|a[6]);
    if(v>4095||crc(a,5)!=c)return false;
    *out=(Reading){a[1],a[2],v};return true;
}

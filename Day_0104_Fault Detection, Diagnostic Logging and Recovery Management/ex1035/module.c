#include "module.h"
#include <string.h>

static uint8_t crc(const uint8_t *a)
{
    uint8_t c=0;
    for(unsigned i=0;i<4;++i){c^=a[i];for(unsigned j=0;j<8;++j)c=(uint8_t)(((unsigned)c<<1)^((c&128U)?7U:0U));}
    return c;
}
void encode(Record r,uint8_t a[5]){a[0]=1;a[1]=r.cause;a[2]=(uint8_t)(r.count>>8);a[3]=(uint8_t)r.count;a[4]=crc(a);}
bool decode(const uint8_t a[5],Record *out)
{
    if(!a||!out||a[0]!=1||a[1]>3||a[4]!=crc(a))return false;
    *out=(Record){a[1],(uint16_t)(((unsigned)a[2]<<8)|a[3])};return true;
}

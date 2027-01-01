#include "module.h"
#include <string.h>

uint16_t crc16(uint16_t c,const uint8_t *a,size_t n)
{
    for(size_t i=0;i<n;++i){
        c=(uint16_t)(c ^ ((uint32_t)a[i]<<8));
        for(unsigned b=0;b<8;++b)c=(uint16_t)(((uint32_t)c<<1)^((c&0x8000U)?0x1021U:0U));
    }
    return c;
}
bool check(const uint8_t *a,size_t n,uint16_t expected){return a && n && crc16(0xffff,a,n)==expected;}

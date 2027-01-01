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

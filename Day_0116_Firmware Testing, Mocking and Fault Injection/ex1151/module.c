#include "module.h"
#include <string.h>

bool build(uint8_t *a,size_t n,uint16_t value)
{
    if(!a || n<4) return false;
    a[0]=0xA5; a[1]=(uint8_t)(value>>8); a[2]=(uint8_t)value;
    a[3]=(uint8_t)(a[0]^a[1]^a[2]);
    return true;
}

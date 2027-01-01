#include "module.h"
#include <string.h>
#include <stdio.h>

bool ack(const uint8_t *a,size_t n,uint16_t *id)
{
    if(!a||!id||n!=4||a[0]!=0x40||a[1]!=2)return false;
    uint16_t v=(uint16_t)(((unsigned)a[2]<<8)|a[3]);
    if(!v)return false;
    *id=v;return true;
}

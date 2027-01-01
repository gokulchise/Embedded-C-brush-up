#include "module.h"
#include <string.h>
bool encode(uint16_t v,uint8_t out[3])
{
    if(!out)return false;
    out[0]=(uint8_t)(v>>8);
    out[1]=(uint8_t)v;
    out[2]=(uint8_t)(out[0]^out[1]);
    return true;
}

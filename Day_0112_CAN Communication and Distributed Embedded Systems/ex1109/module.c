#include "module.h"
#include <string.h>
bool encode(uint8_t seq,uint16_t raw,Frame *out)
{
    if(!out||raw>4095)return false;
    *out=(Frame)
    {
        .id=0x180,.len=3,.data=
        {
            seq,(uint8_t)(raw>>8),(uint8_t)raw
        }
    } ;
    return true;
}
bool decode(Frame f,uint8_t *seq,uint16_t *raw)
{
    if(!seq||!raw||f.id!=0x180||f.len!=3||f.data[1]>15)return false;
    *seq=f.data[0];
    *raw=(uint16_t)(((unsigned)f.data[1]<<8)|f.data[2]);
    return true;
}

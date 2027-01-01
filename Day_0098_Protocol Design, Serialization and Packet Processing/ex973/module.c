#include "module.h"
#include <string.h>
#include <limits.h>

Relation relation(uint8_t last,uint8_t incoming)
{
    uint8_t d=(uint8_t)((unsigned)incoming-(unsigned)last);
    if(!d)return DUPLICATE;
    if(d==128)return AMBIGUOUS;
    return d<128?NEWER:OLDER;
}

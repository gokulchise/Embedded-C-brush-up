#include "module.h"

Order compare(uint8_t a,uint8_t b)
{
    uint8_t d=(uint8_t)(a-b);
    if (!d) return SAME;
    if (d==128) return AMBIGUOUS;
    return d<128?NEWER:OLDER;
}

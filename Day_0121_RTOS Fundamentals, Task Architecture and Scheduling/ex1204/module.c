#include "module.h"
#include <string.h>

bool admit(uint16_t c1,uint16_t t1,uint16_t c2,uint16_t t2)
{
    if(!c1 || !c2 || c1>t1 || c2>t2) return false;
    return (uint64_t)c1*t2+(uint64_t)c2*t1 <= (uint64_t)t1*t2;
}

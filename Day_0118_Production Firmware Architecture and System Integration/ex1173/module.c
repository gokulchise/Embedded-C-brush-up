#include "module.h"
#include <string.h>

Health summary(unsigned required,unsigned known,unsigned good)
{
    if(!required || ((required|known|good)&~7U) || (good&~known)) return INVALID;
    if((known&required)!=required) return UNKNOWN;
    return (good&required)==required?HEALTHY:DEGRADED;
}

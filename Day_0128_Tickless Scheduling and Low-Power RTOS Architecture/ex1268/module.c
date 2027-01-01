#include "module.h"
#include <string.h>
bool counts(uint32_t ticks,uint32_t tick_hz,uint32_t timer_hz,uint32_t max,uint32_t *out)
{
    if(!out||!tick_hz||!timer_hz)return false;
    uint64_t n=(uint64_t)ticks*timer_hz/tick_hz;
    if(!n||n>max)return false;
    *out=(uint32_t)n;
    return true;
}

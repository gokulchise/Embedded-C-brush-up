#include "module.h"
#include <string.h>

bool release(uint32_t now,uint32_t *phase,uint32_t period,uint32_t *missed)
{
    if(!phase || !missed || phase==missed || !period || period>1000) return false;
    uint32_t n=(now-*phase)/period;
    if(!n) return false;
    *phase+=n*period; *missed=n-1U; return true;
}

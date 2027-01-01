#include "module.h"
#include <string.h>
bool advance(Clock *c,uint32_t delta,uint32_t *ticks)
{
    if(!c||!ticks||!c->os_hz||!c->lp_hz||c->rem>=c->lp_hz)return false;
    uint64_t n=(uint64_t)delta*c->os_hz+c->rem,q=n/c->lp_hz;
    if(q>UINT32_MAX)return false;
    c->rem=(uint32_t)(n%c->lp_hz);
    *ticks=(uint32_t)q;
    return true;
}

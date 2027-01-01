#include "module.h"
#include <string.h>

bool start(Delay *d,uint32_t now,uint32_t duration)
{
    if(!d || d->pending || !duration || duration>INT32_MAX) return false;
    *d=(Delay){now,duration,true}; return true;
}
bool poll(Delay *d,uint32_t now)
{
    if(!d || !d->pending || now-d->stamp<d->duration) return false;
    d->pending=false; return true;
}

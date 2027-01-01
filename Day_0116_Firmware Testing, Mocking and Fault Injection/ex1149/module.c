#include "module.h"
#include <string.h>

bool update(Cache *c,Read f,void *ctx)
{
    uint16_t v=0;
    if(!c || !f || !f(ctx,&v) || v>4095) return false;
    *c=(Cache){v,true};
    return true;
}

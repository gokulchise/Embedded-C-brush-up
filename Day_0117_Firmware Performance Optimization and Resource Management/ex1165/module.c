#include "module.h"
#include <string.h>

bool flush(Cache *c,Write write,void *ctx)
{
    if(!c || !write) return false;
    if(c->valid && c->target==c->applied) return true;
    if(!write(ctx,c->target)) return false;
    c->applied=c->target; c->valid=true; return true;
}

#include "module.h"
#include <string.h>

bool capture(Snapshot *s,Read read,void *ctx)
{
    if(!s || !read || s->rev==UINT32_MAX) return false;
    uint16_t a=0,b=0;
    if(!read(ctx,0,&a) || a>4095 || !read(ctx,1,&b) || b>4095) return false;
    *s=(Snapshot){a,b,s->rev+1U}; return true;
}

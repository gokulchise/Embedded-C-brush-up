#include "module.h"
#include <string.h>

bool route(const Router *r,unsigned event,Handler h,void *ctx)
{
    if(!r || event>=4 || !h || (r->mask[event]&~7U)) return false;
    for(unsigned i=0;i<3;++i) if(r->mask[event]&(1U<<i)) h(ctx,i,event);
    return true;
}

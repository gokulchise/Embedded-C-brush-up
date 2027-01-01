#include "module.h"
#include <string.h>

bool startup(Init init,Deinit deinit,void *ctx)
{
    if(!init || !deinit) return false;
    unsigned i=0;
    for(;i<4;++i) if(!init(ctx,i)) {
        while(i) deinit(ctx,--i);
        return false;
    }
    return true;
}

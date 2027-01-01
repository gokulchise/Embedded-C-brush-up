#include "module.h"
#include <string.h>

Result startup(Action acquire,Action release,void *ctx)
{
    if(!acquire || !release) return FAILED;
    for(unsigned i=0;i<3;++i) {
        if(!acquire(ctx,i)) { bool clean=true;
            while(i) { --i; if(!release(ctx,i)) clean=false; }
            return clean?FAILED:UNCERTAIN;
        }
    }
    return READY;
}

#include "module.h"
#include <string.h>

bool initialize(Acquire acquire,Release release,void *ctx)
{
    if(!acquire || !release) return false;
    unsigned i=0;
    while(i<4) {
        if(!acquire(ctx,i)) {
            while(i) release(ctx,--i);
            return false;
        }
        ++i;
    }
    return true;
}

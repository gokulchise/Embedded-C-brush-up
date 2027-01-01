#include "module.h"
#include <string.h>
unsigned drain(unsigned budget,Read read,Consume consume,void *ctx)
{
    if(!read||!consume)return 0;
    unsigned n=0;
    while(n<budget)
    {
        uint8_t v=0;
        if(!read(ctx,&v))break;
        consume(ctx,v);
        ++n;
    }
    return n;
}

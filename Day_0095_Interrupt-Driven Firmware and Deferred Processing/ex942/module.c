#include "module.h"
bool start(Dma *d,uint32_t *token)
{
    if(!token||d->busy||d->gen==UINT32_MAX)return false;
    *token=++d->gen;
    d->busy=true;
    return true;
}
bool complete(Dma *d,uint32_t token,uint16_t value)
{
    if(!d->busy||token!=d->gen)return false;
    d->busy=false;
    d->valid=true;
    d->value=value;
    return true;
}
void cancel_quiesced(Dma *d)
{
    d->busy=false;
}

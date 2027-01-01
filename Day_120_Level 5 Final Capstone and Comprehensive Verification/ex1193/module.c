#include "module.h"
#include <string.h>

bool request(Store *s,uint16_t v)
{
    if(!s||v>1000) return false;
    s->desired=v; return true;
}
bool flush(Store *s,Save save,void *ctx)
{
    if(!s || !save) return false;
    if(s->desired==s->durable) return true;
    if(!save(ctx,s->desired)) return false;
    s->durable=s->desired; return true;
}

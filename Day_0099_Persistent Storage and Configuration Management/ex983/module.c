#include "module.h"

void change(Store *s,uint16_t value,uint32_t now)
{
    if (s->value!=value) { s->value=value; s->stamp=now; s->dirty=true; }
}
bool step(Store *s,uint32_t now,Save save,void *ctx)
{
    if (!s->dirty || !save || (uint32_t)(now-s->stamp)<5U) return false;
    s->stamp=now;
    if (!save(ctx,s->value)) return false;
    s->dirty=false; return true;
}

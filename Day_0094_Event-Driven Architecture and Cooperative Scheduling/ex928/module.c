#include "module.h"

bool post(Events *e,unsigned id)
{
    if(id>=32) return false;
    e->pending|=UINT32_C(1)<<id; return true;
}
uint32_t take(Events *e,uint32_t mask)
{
    uint32_t out=e->pending&mask; e->pending&=~mask; return out;
}

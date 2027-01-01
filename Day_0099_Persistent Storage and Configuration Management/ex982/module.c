#include "module.h"

bool commit(Config *c,uint32_t expected,uint16_t v)
{
    if (!c || c->rev!=expected || c->rev==UINT32_MAX || v>4095) return false;
    c->value=v; ++c->rev; return true;
}

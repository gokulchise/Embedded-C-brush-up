#include "module.h"
#include <string.h>

bool acquire(Lease *l,uint32_t *token)
{
    if(!l || !token || l->held || l->gen==UINT32_MAX) return false;
    l->held=true; *token=++l->gen; return true;
}
bool release(Lease *l,uint32_t token)
{
    if(!l || !l->held || token!=l->gen) return false;
    l->held=false; return true;
}

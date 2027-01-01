#include "module.h"
#include <string.h>
bool give(Sem *s)
{
    if(!s || s->count>=8) return false;
    ++s->count;
    return true;
}
bool take(Sem *s)
{
    if(!s || !s->count || s->count>8) return false;
    --s->count;
    return true;
}

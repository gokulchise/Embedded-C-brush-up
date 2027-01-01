#include "module.h"
#include <string.h>

bool lock(Lock *s)
{
    if(!s || s->depth>=8) return false;
    ++s->depth; return true;
}
bool request(Lock *s)
{
    if(!s) return false;
    if(!s->depth) return true;
    s->pending=true; return false;
}
bool unlock(Lock *s,bool *dispatch)
{
    if(!s || !dispatch || !s->depth) return false;
    --s->depth; *dispatch=!s->depth&&s->pending;
    if(*dispatch) s->pending=false;
    return true;
}

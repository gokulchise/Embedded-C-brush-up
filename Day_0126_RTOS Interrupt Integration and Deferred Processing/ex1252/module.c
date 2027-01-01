#include "module.h"
#include <string.h>
bool enter(Critical *c,unsigned *token)
{
    if(!c||!token||c->depth>=4)return false;
    c->saved[c->depth]=c->masked;
    c->masked=true;
    *token=++c->depth;
    return true;
}
bool leave(Critical *c,unsigned token)
{
    if(!c||!c->depth||token!=c->depth)return false;
    c->masked=c->saved[--c->depth];
    return true;
}

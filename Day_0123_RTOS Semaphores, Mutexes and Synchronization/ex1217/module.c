#include "module.h"
#include <string.h>
void give(Sem *s)
{
    if(s) s->pending=true;
}
bool take(Sem *s)
{
    if(!s || !s->pending) return false;
    s->pending=false;
    return true;
}

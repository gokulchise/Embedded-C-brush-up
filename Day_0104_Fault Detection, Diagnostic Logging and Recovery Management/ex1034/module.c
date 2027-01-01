#include "module.h"
#include <string.h>

void event(Control *c,bool critical)
{
    if(critical){c->mode=LOCKED;return;}
    if(c->warnings<3)++c->warnings;
    if(c->warnings>=3)c->mode=LOCKED;
    else if(c->mode==NORMAL)c->mode=DEGRADED;
}
bool reset(Control *c,bool clear,bool authorized)
{
    if(!clear||!authorized)return false;
    *c=(Control){0};return true;
}

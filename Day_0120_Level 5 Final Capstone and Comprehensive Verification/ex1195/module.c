#include "module.h"
#include <string.h>

bool apply(Output *s,uint16_t duty,Write write,void *ctx)
{
    if(!s || !write || duty>1000 || (duty && (!s->known||s->locked))) return false;
    if(!write(ctx,duty)){s->known=false;s->locked=true;return false;}
    s->known=true;s->confirmed=duty;return true;
}
bool reconcile(Output *s,Write write,void *ctx)
{
    if(!apply(s,0,write,ctx)) return false;
    s->locked=false;return true;
}

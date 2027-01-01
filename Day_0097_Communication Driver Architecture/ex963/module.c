#include "module.h"
#include <string.h>
#include <limits.h>

Outcome execute(Attempt f,void *ctx,bool idempotent,unsigned *attempts)
{
    if(!f||!attempts)return PERMANENT;
    *attempts=0;
    Outcome r=PERMANENT;
    while(*attempts<3){++*attempts;r=f(ctx);if(r!=NO_EFFECT && !(r==UNCERTAIN&&idempotent))break;}
    return r;
}

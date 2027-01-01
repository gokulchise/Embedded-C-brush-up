#include "module.h"
#include <string.h>
#include <limits.h>

bool claim(Lease *s,unsigned dev,unsigned mode,uint32_t hz,Configure f,void *ctx,uint32_t *token)
{
    if(!s||!f||!token||s->owned||dev>=4||mode>3||!hz||s->gen==UINT32_MAX)return false;
    if(!f(ctx,mode,hz))return false;
    s->owned=true;s->device=dev;*token=++s->gen;return true;
}
bool release(Lease *s,unsigned dev,uint32_t token)
{
    if(!s||!s->owned||s->device!=dev||s->gen!=token)return false;
    s->owned=false;return true;
}

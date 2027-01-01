#include "module.h"
#include <string.h>
#include <stdio.h>

bool reserve(Id *s,uint16_t *out)
{
    if(!out||s->active)return false;
    s->last=s->last==UINT16_MAX?1U:(uint16_t)(s->last+1U);
    s->active=s->last;*out=s->active;return true;
}
bool release(Id *s,uint16_t id)
{
    if(!id||id!=s->active)return false;
    s->active=0;return true;
}

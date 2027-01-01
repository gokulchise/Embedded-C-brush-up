#include "module.h"
#include <string.h>

bool open_session(Session *s,uint32_t *token)
{
    if(!s || !token || s->active || s->token==UINT32_MAX) return false;
    ++s->token;s->active=true;*token=s->token;return true;
}
bool accepts(const Session *s,uint32_t token){return s && s->active && s->token==token;}
bool cancel(Session *s,uint32_t token){if(!accepts(s,token))return false;s->active=false;return true;}

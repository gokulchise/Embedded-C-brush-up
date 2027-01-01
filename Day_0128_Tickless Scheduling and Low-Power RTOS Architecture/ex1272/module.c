#include "module.h"
#include <string.h>
void changed(Idle *s,bool pending)
{
    s->pending=pending;
    if(s->generation==UINT32_MAX)s->exhausted=true;
    else ++s->generation;
}
bool prepare(const Idle *s,uint32_t *token)
{
    if(!s||!token||s->pending||s->exhausted)return false;
    *token=s->generation;
    return true;
}
bool commit(const Idle *s,uint32_t token,bool wake_pending)
{
    return s&&!s->pending&&!s->exhausted&&!wake_pending&&s->generation==token;
}

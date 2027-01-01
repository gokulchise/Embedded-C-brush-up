#include "module.h"
#include <string.h>
void publish(Mailbox *m,uint16_t v)
{
    if(!m)return;
    if(m->full&&m->lost<UINT32_MAX)++m->lost;
    m->value=v;
    m->full=true;
}
bool take(Mailbox *m,uint16_t *out)
{
    if(!m||!out||!m->full)return false;
    *out=m->value;
    m->full=false;
    return true;
}

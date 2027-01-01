#include "command.h"
#include <stdint.h>
#include <stddef.h>
typedef Status (*Handler)(Motor *,const Command *);
static Status configure(Motor *m,const Command *c)
{
    if(m->running)return INVALID_STATE;
    if(c->payload.rpm==0U||c->payload.rpm>3000U)return INVALID_VALUE;
    m->speed=c->payload.rpm;return OK;
}
static Status start(Motor *m,const Command *c)
{
    (void)c;
    if(m->running||m->speed==0U||m->speed>3000U)return INVALID_STATE;
    m->running=true;return OK;
}
static Status stop(Motor *m,const Command *c)
{
    (void)c;m->running=false;return OK;
}
static const Handler handlers[]={ [CMD_CONFIG]=configure,[CMD_START]=start,[CMD_STOP]=stop };
_Static_assert(sizeof handlers/sizeof handlers[0]==CMD_COUNT,"Dispatch table size");
Status Dispatch(Motor *m,Command c)
{
    if(!m)return INVALID_ARGUMENT;
    if((uintmax_t)c.id>=(uintmax_t)CMD_COUNT)return INVALID_COMMAND;
    Handler h=handlers[(size_t)c.id];if(!h)return INVALID_COMMAND;
    Motor candidate=*m;Status result=h(&candidate,&c);
    if(result==OK)*m=candidate;
    return result;
}

#include "module.h"
#include <string.h>
bool acquire(Buffer *b,uint32_t *token)
{
    if(!b||!token||b->state!=FREE||b->gen==UINT32_MAX)return false;
    ++b->gen;
    b->state=PRODUCER;
    *token=b->gen;
    return true;
}
bool publish(Buffer *b,uint32_t token,uint16_t v)
{
    if(!b||b->state!=PRODUCER||token!=b->gen)return false;
    b->value=v;
    b->state=QUEUED;
    return true;
}
bool receive(Buffer *b,uint32_t token,uint16_t *out)
{
    if(!b||!out||b->state!=QUEUED||token!=b->gen)return false;
    *out=b->value;
    b->state=CONSUMER;
    return true;
}
bool release(Buffer *b,uint32_t token)
{
    if(!b||b->state!=CONSUMER||token!=b->gen)return false;
    b->state=FREE;
    return true;
}

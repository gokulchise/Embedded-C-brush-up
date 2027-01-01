#include "module.h"
#include <string.h>
bool send(Box *b,uint16_t v)
{
    if(!b||b->closed||b->full)return false;
    b->value=v;
    b->full=true;
    return true;
}
void close_box(Box *b)
{
    if(b)b->closed=true;
}
Result receive(Box *b,uint16_t *out)
{
    if(!b||!out)return INVALID;
    if(!b->full)return b->closed?CLOSED:EMPTY;
    *out=b->value;
    b->full=false;
    return DATA;
}

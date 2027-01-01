#include "module.h"
#include <string.h>
bool notify(Box *b,uint32_t value,bool overwrite)
{
    if(!b||(b->pending&&!overwrite))return false;
    b->value=value;
    b->pending=true;
    return true;
}
bool receive(Box *b,uint32_t *out)
{
    if(!b||!out||!b->pending)return false;
    *out=b->value;
    b->pending=false;
    return true;
}

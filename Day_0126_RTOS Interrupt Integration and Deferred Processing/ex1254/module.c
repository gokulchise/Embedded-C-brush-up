#include "module.h"
#include <string.h>
bool begin(Transfer *t,uint32_t *token)
{
    if(!t||!token||t->active||t->gen==UINT32_MAX)return false;
    *token=++t->gen;
    t->active=true;
    return true;
}
bool cancel(Transfer *t,bool quiescent)
{
    if(!t||!t->active||!quiescent)return false;
    t->active=false;
    return true;
}
bool complete(Transfer *t,uint32_t token)
{
    if(!t||!t->active||token!=t->gen)return false;
    t->active=false;
    return true;
}

#include "module.h"
#include <string.h>
bool arm(Timer *t,uint32_t *token)
{
    if(!t||!token||t->gen==UINT32_MAX)return false;
    *token=++t->gen;
    t->armed=true;
    return true;
}
bool expire(Timer *t,uint32_t token)
{
    if(!t||!t->armed||token!=t->gen)return false;
    t->armed=false;
    return true;
}
void cancel(Timer *t)
{
    if(t)t->armed=false;
}

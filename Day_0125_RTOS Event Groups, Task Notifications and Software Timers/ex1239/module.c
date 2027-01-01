#include "module.h"
#include <string.h>
void give(Notify *n)
{
    if(n && n->count<UINT32_MAX) ++n->count;
}
uint32_t take(Notify *n,bool all)
{
    if(!n||!n->count)return 0;
    uint32_t old=n->count;
    n->count=all?0:old-1;
    return old;
}

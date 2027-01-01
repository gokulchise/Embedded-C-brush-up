#include "module.h"
#include <string.h>
bool reserve(Arena *a,size_t n,size_t align,size_t *offset)
{
    if(!a||!offset||!n||!align||align>16||(align&(align-1))||a->used>128)return false;
    size_t start=(a->used+align-1)&~(align-1);
    if(n>128-start)return false;
    a->used=start+n;
    *offset=start;
    return true;
}

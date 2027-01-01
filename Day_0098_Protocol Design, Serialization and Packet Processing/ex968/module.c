#include "module.h"
#include <string.h>
#include <limits.h>

bool append(Writer *w,uint8_t tag,uint16_t v)
{
    if(!w||!w->a||w->pos>w->cap||w->cap-w->pos<3)return false;
    size_t i=w->pos;
    w->a[i]=tag;w->a[i+1]=(uint8_t)(v>>8);w->a[i+2]=(uint8_t)v;
    w->pos+=3;return true;
}

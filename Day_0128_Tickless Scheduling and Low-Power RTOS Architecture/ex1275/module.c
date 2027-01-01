#include "module.h"
#include <string.h>
bool capture(Wake *w,unsigned snapshot)
{
    if(!w||(snapshot&~15U))return false;
    w->pending|=snapshot;
    return true;
}
unsigned take(Wake *w,unsigned mask)
{
    if(!w||(mask&~15U))return 0;
    unsigned v=w->pending&mask;
    w->pending&=~v;
    return v;
}

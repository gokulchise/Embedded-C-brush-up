#include "module.h"
#include <string.h>
bool take(Quota *q,unsigned id,unsigned n)
{
    if(!q||id>=3||!n||n>32-q->used[id]||n>64-q->total)return false;
    q->used[id]+=n;
    q->total+=n;
    return true;
}
bool release(Quota *q,unsigned id,unsigned n)
{
    if(!q||id>=3||!n||n>q->used[id])return false;
    q->used[id]-=n;
    q->total-=n;
    return true;
}

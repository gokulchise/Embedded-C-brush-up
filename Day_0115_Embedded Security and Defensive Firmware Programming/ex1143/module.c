#include "module.h"
#include <string.h>

bool admit(Replay *r,uint32_t seq,bool verified,bool committed)
{
    if(!r || !verified || !committed || seq<=r->last) return false;
    r->last=seq;
    return true;
}

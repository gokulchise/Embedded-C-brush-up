#include "module.h"

bool select_ready(Arbiter *a,unsigned mask,unsigned *out)
{
    if(!out || (mask&~15U)) return false;
    for(unsigned k=0;k<4;++k) {
        unsigned i=(a->next+k)%4U;
        if(mask&(1U<<i)) { *out=i; a->next=(i+1U)%4U; return true; }
    }
    return false;
}

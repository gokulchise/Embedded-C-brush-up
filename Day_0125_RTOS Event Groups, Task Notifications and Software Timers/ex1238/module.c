#include "module.h"
#include <string.h>
bool wake(unsigned *flags,const Waiter w[3],unsigned *ready)
{
    if(!flags || !w || !ready || flags==ready || (*flags&~15U)) return false;
    unsigned snapshot=*flags, selected=0, clear=0;
    for(unsigned i=0;i<3;++i)
    {
        if(!w[i].mask || (w[i].mask&~15U)) return false;
        unsigned found=snapshot&w[i].mask;
        if(found && (!w[i].all || found==w[i].mask))
        {
            selected|=1U<<i;
            if(w[i].clear) clear|=w[i].mask;
        }
    }
    *flags=snapshot&~clear;
    *ready=selected;
    return true;
}

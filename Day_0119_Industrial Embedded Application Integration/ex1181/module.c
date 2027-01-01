#include "module.h"
#include <string.h>

bool primary(unsigned faults,unsigned *id)
{
    if(!id || !faults || (faults&~15U)) return false;
    for(unsigned i=4;i>0;--i) if(faults&(1U<<(i-1))) { *id=i-1; return true; }
    return false;
}

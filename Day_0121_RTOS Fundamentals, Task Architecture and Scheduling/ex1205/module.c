#include "module.h"
#include <string.h>

int edf(uint32_t now,unsigned ready,const uint32_t deadline[3])
{
    if(!deadline || (ready&~7U)) return -1;
    int best=-1; uint32_t min=0;
    for(unsigned i=0;i<3;++i) if(ready&(1U<<i)) { uint32_t d=deadline[i]-now; if(d>INT32_MAX) return -1; if(best<0 || d<min){best=(int)i;min=d;} }
    return best;
}

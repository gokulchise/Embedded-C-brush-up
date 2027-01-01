#include "module.h"
#include <string.h>

int choose(unsigned ready,const unsigned priority[3])
{
    if(!priority || (ready&~7U)) return -1;
    int best=-1;
    for(unsigned i=0;i<3;++i) {
        if(priority[i]>3) return -1;
        if((ready&(1U<<i)) && (best<0 || priority[i]<priority[(unsigned)best])) best=(int)i;
    }
    return best;
}

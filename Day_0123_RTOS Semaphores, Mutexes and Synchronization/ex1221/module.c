#include "module.h"
#include <string.h>
int waiter(unsigned mask,const unsigned p[4])
{
    if(!p || (mask&~15U)) return -1;
    int best=-1;
    for(unsigned i=0;i<4;++i)
    {
        if(p[i]>3)return -1;
        if((mask&(1U<<i))&&(best<0||p[i]<p[(unsigned)best]))best=(int)i;
    }
    return best;
}

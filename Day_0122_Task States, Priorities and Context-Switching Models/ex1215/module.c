#include "module.h"
#include <string.h>

bool init(Priority *p,const unsigned base[3])
{
    if(!p || !base || base[0]>7 || base[1]>7 || base[2]>7) return false;
    Priority n={{base[0],base[1],base[2]},{base[0],base[1],base[2]}}; *p=n; return true;
}
bool boost(Priority *p,unsigned id,unsigned value)
{
    if(!p || id>=3 || value>p->base[id]) return false;
    p->effective[id]=value; return true;
}
bool clear(Priority *p,unsigned id) { if(!p || id>=3) return false; p->effective[id]=p->base[id]; return true; }
int choose(const Priority *p,unsigned ready)
{
    if(!p || (ready&~7U)) return -1;
    int best=-1; for(unsigned i=0;i<3;++i) if((ready&(1U<<i)) && (best<0 || p->effective[i]<p->effective[(unsigned)best])) best=(int)i;
    return best;
}

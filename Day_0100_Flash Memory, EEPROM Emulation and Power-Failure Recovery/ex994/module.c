#include "module.h"

int choose(const unsigned count[N],unsigned active,unsigned eligible)
{
    if(active>=N) return -1;
    int best=-1;
    for(unsigned i=0;i<N;++i) if(i!=active && (eligible&(1U<<i)) && count[i]<LIMIT && (best<0 || count[i]<count[(unsigned)best])) best=(int)i;
    return best;
}
bool record_erase(unsigned count[N],unsigned i)
{
    if(i>=N || count[i]>=LIMIT) return false;
    ++count[i]; return true;
}

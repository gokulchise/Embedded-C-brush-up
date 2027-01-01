#include "module.h"
#include <string.h>

int tick(Kernel *k)
{
    static const unsigned period[]={3,5,7},cost[]={1,2,1};
    for(unsigned i=0;i<3;++i) if(k->tick%period[i]==0) {
        if(k->remaining[i] && k->missed[i]<UINT32_MAX) ++k->missed[i];
        k->remaining[i]=cost[i];
    }
    int id=-1;
    for(unsigned i=0;i<3;++i) if(k->remaining[i]) { --k->remaining[i]; if(k->ran[i]<UINT32_MAX) ++k->ran[i]; id=(int)i; break; }
    if(id<0 && k->idle<UINT32_MAX) ++k->idle;
    ++k->tick; return id;
}

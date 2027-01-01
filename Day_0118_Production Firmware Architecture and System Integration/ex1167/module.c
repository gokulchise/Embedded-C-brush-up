#include "module.h"
#include <string.h>

bool order(const unsigned deps[4],unsigned out[4])
{
    if(!deps || !out) return false;
    unsigned done=0, tmp[4];
    for(unsigned j=0;j<4;++j) {
        unsigned i;
        for(i=0;i<4;++i) if(!(done&(1U<<i)) && !(deps[i]&~done)) break;
        if(i==4) return false;
        tmp[j]=i; done|=1U<<i;
    }
    memcpy(out,tmp,sizeof tmp); return true;
}

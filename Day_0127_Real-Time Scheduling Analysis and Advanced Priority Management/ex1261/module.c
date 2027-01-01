#include "module.h"
#include <string.h>
bool inherit(const unsigned base[4],const int wait[4],unsigned out[4])
{
    if(!base||!wait||!out)return false;
    unsigned p[4];
    for(unsigned i=0;i<4;++i)
    {
        if(base[i]>3||wait[i]<-1||wait[i]>3)return false;
        p[i]=base[i];
    }
    for(unsigned k=0;k<4;++k)for(unsigned i=0;i<4;++i)if(wait[i]>=0)
    {
        unsigned j=(unsigned)wait[i];
        if(p[i]<p[j])p[j]=p[i];
    }
    memcpy(out,p,sizeof p);
    return true;
}

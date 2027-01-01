#include "module.h"
#include <string.h>
bool effective(unsigned base,unsigned mask,const unsigned p[4],unsigned *out)
{
    if(!p||!out||base>3||(mask&~15U))return false;
    unsigned v=base;
    for(unsigned i=0;i<4;++i)
    {
        if(p[i]>3)return false;
        if((mask&(1U<<i))&&p[i]<v)v=p[i];
    }
    *out=v;
    return true;
}

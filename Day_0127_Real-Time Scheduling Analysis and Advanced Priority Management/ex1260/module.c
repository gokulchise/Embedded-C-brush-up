#include "module.h"
#include <string.h>
bool ceiling(const unsigned p[4],unsigned users,unsigned *out)
{
    if(!p||!out||!users||(users&~15U))return false;
    unsigned v=4;
    for(unsigned i=0;i<4;++i)
    {
        if(p[i]>3)return false;
        if((users&(1U<<i))&&p[i]<v)v=p[i];
    }
    *out=v;
    return true;
}

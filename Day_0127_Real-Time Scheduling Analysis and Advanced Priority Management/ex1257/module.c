#include "module.h"
#include <string.h>
bool rank(const uint16_t p[4],unsigned out[4])
{
    if(!p||!out)return false;
    unsigned a[4]=
    {
        0,1,2,3
    };
    for(unsigned i=0;i<4;++i)if(!p[i])return false;
    for(unsigned i=1;i<4;++i)
    {
        unsigned v=a[i],j=i;
        while(j&&p[a[j-1]]>p[v])
        {
            a[j]=a[j-1];
            --j;
        }
        a[j]=v;
    }
    memcpy(out,a,sizeof a);
    return true;
}

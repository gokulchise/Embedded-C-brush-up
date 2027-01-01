#include "module.h"
#include <string.h>
Result detect(const int owner[4])
{
    if(!owner)return INVALID;
    for(unsigned i=0;i<4;++i)if(owner[i]<-1||owner[i]>3)return INVALID;
    for(unsigned i=0;i<4;++i)
    {
        unsigned seen=0;
        int j=(int)i;
        while(j>=0)
        {
            unsigned b=1U<<(unsigned)j;
            if(seen&b)return CYCLE;
            seen|=b;
            j=owner[(unsigned)j];
        }
    }
    return ACYCLIC;
}

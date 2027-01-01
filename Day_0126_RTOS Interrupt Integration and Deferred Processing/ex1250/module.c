#include "module.h"
#include <string.h>
int dispatch(unsigned *pending,unsigned enabled)
{
    if(!pending||(*pending&~15U)||(enabled&~15U))return -1;
    unsigned mask=*pending&enabled;
    for(unsigned i=0;i<4;++i)if(mask&(1U<<i))
    {
        *pending&=~(1U<<i);
        return (int)i;
    }
    return -1;
}

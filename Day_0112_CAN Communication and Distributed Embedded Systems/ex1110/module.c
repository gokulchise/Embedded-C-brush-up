#include "module.h"
#include <string.h>
int choose(const uint16_t *ids,size_t n)
{
    if(!ids||!n||n>8)return -1;
    size_t b=0;
    for(size_t i=0;i<n;i++)
    {
        if(ids[i]>2047)return -1;
        if(ids[i]<ids[b])b=i;
    }
    return (int)b;
}

#include "module.h"
#include <string.h>
unsigned write_many(uint16_t map[4],unsigned addr,unsigned qty,const uint16_t *values)
{
    if(!qty||qty>4||!values)return 3;
    if(!map||addr>=4||qty>4-addr)return 2;
    uint16_t t[4];
    memcpy(t,values,qty*sizeof(*t));
    for(unsigned i=0;i<qty;i++)if(t[i]>1000)return 3;
    memcpy(map+addr,t,qty*sizeof(*t));
    return 0;
}

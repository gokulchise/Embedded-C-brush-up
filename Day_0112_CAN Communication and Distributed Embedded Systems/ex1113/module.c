#include "module.h"
#include <string.h>
bool beat(Nodes *n,unsigned id,uint32_t now)
{
    if(!n||id>=4)return false;
    n->stamp[id]=now;
    n->seen|=1U<<id;
    return true;
}
unsigned online(const Nodes *n,uint32_t now)
{
    unsigned m=0;
    for(unsigned i=0;i<4;i++)if((n->seen&(1U<<i))&&now-n->stamp[i]<10U)m|=1U<<i;
    return m;
}

#include "module.h"
#include <string.h>
int begin(Buffers *b)
{
    if(!b)return -1;
    for(unsigned i=0;i<2;++i)if(b->state[i]==FREE)
    {
        b->state[i]=FILLING;
        return (int)i;
    }
    return -1;
}
bool complete(Buffers *b,unsigned id,uint16_t value)
{
    if(!b||id>=2||b->state[id]!=FILLING)return false;
    b->value[id]=value;
    b->state[id]=READY;
    return true;
}
bool claim(Buffers *b,unsigned id,uint16_t *out)
{
    if(!b||!out||id>=2||b->state[id]!=READY)return false;
    *out=b->value[id];
    b->state[id]=READING;
    return true;
}
bool release(Buffers *b,unsigned id)
{
    if(!b||id>=2||b->state[id]!=READING)return false;
    b->state[id]=FREE;
    return true;
}

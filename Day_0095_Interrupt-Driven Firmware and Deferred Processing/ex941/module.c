#include "module.h"
bool begin(Buffers *b,unsigned i)
{
    if(i>=2||b->state[i]!=FREE)return false;
    b->state[i]=FILL;
    return true;
}
bool publish(Buffers *b,unsigned i,uint16_t v)
{
    if(i>=2||b->state[i]!=FILL)return false;
    b->value[i]=v;
    b->state[i]=READY;
    return true;
}
bool acquire(Buffers *b,unsigned i,uint16_t *out)
{
    if(!out||i>=2||b->state[i]!=READY)return false;
    *out=b->value[i];
    b->state[i]=READ;
    return true;
}
bool release(Buffers *b,unsigned i)
{
    if(i>=2||b->state[i]!=READ)return false;
    b->state[i]=FREE;
    return true;
}

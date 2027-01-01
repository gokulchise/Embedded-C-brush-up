#include "module.h"
#include <string.h>
void init(Stack *s)
{
    memset(s->low,0xA5,4);
    memset(s->stack,0xCC,64);
    memset(s->high,0x5A,4);
}
bool intact(const Stack *s)
{
    if(!s)return false;
    for(unsigned i=0;i<4;++i)if(s->low[i]!=0xA5||s->high[i]!=0x5A)return false;
    return true;
}

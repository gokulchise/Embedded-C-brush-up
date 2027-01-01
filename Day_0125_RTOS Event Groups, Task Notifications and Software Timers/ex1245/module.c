#include "module.h"
#include <string.h>
bool post(Service *s,unsigned id)
{
    if(!s||id>=3||s->pending[id]>=8)return false;
    ++s->pending[id];
    return true;
}
int next(Service *s,unsigned *budget)
{
    if(!s||!budget||!*budget)return -1;
    for(unsigned j=0;j<3;++j)
    {
        unsigned i=(s->cursor+j)%3U;
        if(s->pending[i])
        {
            --s->pending[i];
            --*budget;
            s->cursor=(i+1U)%3U;
            return (int)i;
        }
    }
    return -1;
}

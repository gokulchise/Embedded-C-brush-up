#include "module.h"
#include <string.h>
int select_queue(const unsigned count[4],unsigned *cursor)
{
    if(!count||!cursor||*cursor>=4)return -1;
    for(unsigned i=0;i<4;++i)if(count[i]>4)return -1;
    for(unsigned j=0;j<4;++j)
    {
        unsigned i=(*cursor+j)%4;
        if(count[i])
        {
            *cursor=(i+1)%4;
            return (int)i;
        }
    }
    return -1;
}

#include "module.h"
#include <string.h>

int select_rr(unsigned mask,unsigned *cursor)
{
    if(!cursor || *cursor>=4 || (mask&~15U)) return -1;
    for(unsigned k=0;k<4;++k) { unsigned i=(*cursor+k)%4U; if(mask&(1U<<i)) { *cursor=(i+1U)%4U; return (int)i; } }
    return -1;
}

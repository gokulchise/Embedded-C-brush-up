#include "module.h"
#include <string.h>

int select_ready(unsigned mask)
{
    if(mask&~255U) return -1;
    for(unsigned i=0;i<8;++i) if(mask&(1U<<i)) return (int)i;
    return -1;
}

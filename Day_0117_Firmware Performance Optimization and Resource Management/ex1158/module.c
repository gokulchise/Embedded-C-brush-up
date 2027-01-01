#include "module.h"
#include <string.h>

bool charge(Budget *b,uint32_t cost)
{
    if(!b || cost>b->remaining) return false;
    b->remaining-=cost;
    return true;
}

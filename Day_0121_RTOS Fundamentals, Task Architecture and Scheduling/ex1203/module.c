#include "module.h"
#include <string.h>

bool reserve(Budget *b,unsigned cost)
{
    if(!b || !cost || cost>b->remaining) return false;
    b->remaining-=cost; return true;
}
void replenish(Budget *b,unsigned limit) { if(b) b->remaining=limit; }

#include "module.h"
#include <string.h>
bool accept(Tracker *t,uint8_t seq)
{
    if(!t->seen)
    {
        t->seen=true;
        t->seq=seq;
        return true;
    }
    unsigned d=(uint8_t)(seq-t->seq);
    if(!d||d>=128)return false;
    unsigned gap=d-1;
    t->missed=gap>UINT32_MAX-t->missed?UINT32_MAX:t->missed+gap;
    t->seq=seq;
    return true;
}

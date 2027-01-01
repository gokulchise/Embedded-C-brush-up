#include "module.h"
#include <string.h>

bool wait_bits(unsigned *flags,unsigned mask,bool all,bool consume,unsigned *out)
{
    if(!flags || !out || flags==out || !mask || (mask&~15U) || (*flags&~15U)) return false;
    unsigned found=*flags&mask;
    if(!found || (all&&found!=mask)) return false;
    if(consume) *flags&=~found;
    *out=found; return true;
}

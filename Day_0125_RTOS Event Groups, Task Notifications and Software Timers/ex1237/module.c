#include "module.h"
#include <string.h>
bool update(unsigned *flags,unsigned mask,bool set)
{
    if (!flags || (*flags & ~15U) || (mask & ~15U)) return false;
    *flags = set ? (*flags | mask) : (*flags & ~mask);
    return true;
}

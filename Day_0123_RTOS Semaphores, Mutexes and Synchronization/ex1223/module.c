#include "module.h"
#include <string.h>
bool allowed(unsigned held,unsigned rank)
{
    if(rank>=4 || (held&~15U))return false;
    return (held & ~((1U<<rank)-1U))==0;
}

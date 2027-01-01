#include "module.h"
#include <string.h>

bool allowed(unsigned role,unsigned command)
{
    static const unsigned masks[]={1U,3U,7U};
    return role<3 && command<3 && (masks[role] & (1U<<command))!=0;
}

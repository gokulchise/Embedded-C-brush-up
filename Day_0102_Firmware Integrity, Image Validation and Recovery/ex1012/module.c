#include "module.h"
#include <string.h>

int select_slot(const Slot s[2],uint32_t floor)
{
    int best=-1;for(int i=0;i<2;++i)if(s[i].eligible && s[i].confirmed && s[i].version>=floor && (best<0 || s[i].version>s[best].version))best=i;return best;
}

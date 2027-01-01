#include "module.h"
#include <string.h>

bool permits(uint32_t floor,uint32_t version){return version>=floor;}
bool advance(uint32_t *floor,uint32_t version,bool authenticated,bool confirmed)
{
    if(!floor || !authenticated || !confirmed || version<*floor)return false;
    *floor=version;return true;
}

#include "module.h"
#include <string.h>
bool inspect(const uint8_t *a,size_t n,size_t *unused,bool *low)
{
    if(!a||!n||!unused||!low)return false;
    size_t i=0;
    while(i<n&&a[i]==0xA5)++i;
    *unused=i;
    *low=i<16;
    return true;
}

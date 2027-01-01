#include "module.h"
#include <string.h>
bool timing(uint32_t baud,uint32_t *t15,uint32_t *t35)
{
    if(!baud||!t15||!t35||t15==t35)return false;
    *t15=baud>19200?750U:(uint32_t)((16500000ULL+baud-1)/baud);
    *t35=baud>19200?1750U:(uint32_t)((38500000ULL+baud-1)/baud);
    return true;
}

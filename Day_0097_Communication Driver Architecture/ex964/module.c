#include "module.h"
#include <string.h>
#include <limits.h>

bool valid(Window w, Desc d)
{
    if(!w.size||w.size-1U>UINT32_MAX-w.base||!d.count||d.count>65535U||
       (d.width!=1&&d.width!=2&&d.width!=4)||d.addr%d.width||d.addr<w.base)return false;
    uint32_t offset=d.addr-w.base;
    return offset<w.size&&d.count<=(w.size-offset)/d.width;
}

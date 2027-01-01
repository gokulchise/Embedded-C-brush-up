#include "module.h"
#include <string.h>

bool utilization(uint32_t busy,uint32_t total,uint16_t *out)
{
    if (!out || !total || busy>total) return false;
    *out=(uint16_t)(((uint64_t)busy*1000U+total/2U)/total);
    return true;
}

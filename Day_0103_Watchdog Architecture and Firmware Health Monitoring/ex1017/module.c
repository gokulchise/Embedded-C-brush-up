#include "module.h"
#include <string.h>

bool fresh(uint32_t now, uint32_t stamp, uint32_t limit)
{
    return limit && limit <= INT32_MAX && now - stamp < limit;
}

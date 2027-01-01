#include "module.h"
#include <string.h>

bool fresh(uint32_t now,uint32_t stamp,uint32_t limit)
{
    return now-stamp<limit;
}
bool mutant(uint32_t now,uint32_t stamp,uint32_t limit)
{
    return now-stamp<=limit;
}

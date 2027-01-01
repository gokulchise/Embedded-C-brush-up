#include "module.h"
#include <string.h>

bool fits(uint32_t base, uint32_t size, uint32_t addr, uint32_t len)
{
    if (!size || size - 1U > UINT32_MAX - base || !len || addr < base)
        return false;
    uint32_t offset = addr - base;
    return offset < size && len <= size - offset;
}

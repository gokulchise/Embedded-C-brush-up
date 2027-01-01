#include "module.h"
#include <string.h>

bool vector_ok(uint32_t sp, uint32_t reset)
{
    uint32_t pc = reset & ~UINT32_C(1);
    return sp > UINT32_C(0x20000000) && sp <= UINT32_C(0x20020000)
        && sp % 8U == 0 && (reset & 1U)
        && pc >= UINT32_C(0x08008000) && pc < UINT32_C(0x08010000);
}

#include "module.h"

Status convert(uint16_t raw, uint16_t *out) {
    if (!out) return INVALID;
    if (raw > 4095U) return RANGE;
    *out = (uint16_t)((uint32_t)raw * 3300U / 4095U);
    return OK;
}

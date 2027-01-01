#include "module.h"
#include <string.h>

bool decode(const uint8_t *a, size_t n, int32_t *out) {
    if (!a || n != 2 || !out) return false;
    uint32_t u = ((uint32_t)a[0] << 8) | a[1];
    *out = (int32_t)u - (u >= 32768U ? 65536 : 0);
    return true;
}

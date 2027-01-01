#include "module.h"
#include <string.h>

bool decode(const uint8_t *a, size_t n, Manifest *out)
{
    if (!a || !out || n != 7 || a[0]!=1 || a[1]!=7 || !a[2]) return false;
    Manifest m={a[1],a[2],(uint16_t)((unsigned)a[3]*256U+a[4]),
                (uint16_t)((unsigned)a[5]*256U+a[6])};
    if (!m.length || m.length>64) return false;
    *out=m;
    return true;
}

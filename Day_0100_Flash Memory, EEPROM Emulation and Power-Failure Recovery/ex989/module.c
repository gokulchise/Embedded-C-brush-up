#include "module.h"

size_t program_prefix(uint8_t f[4],const uint8_t a[4],size_t budget)
{
    size_t i=0;
    while (i<4 && i<budget && (f[i]&a[i])==a[i]) { f[i]&=a[i]; ++i; }
    return i;
}

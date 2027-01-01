#include "module.h"
#include <string.h>

Status probe(Read f, void *ctx, uint8_t expected)
{
    uint8_t v = 0;
    if (!f) return INVALID;
    if (!f(ctx, 0x0FU, &v)) return IO;
    return v == expected ? OK : WRONG;
}

#include "module.h"
#include <string.h>

bool configure(Read r, Write w, void *ctx, uint8_t mask, uint8_t value) {
    uint8_t old;
    if (!r || !w || (mask & 0xF0U) || (value & (uint8_t)~mask)) return false;
    if (!r(ctx,&old)) return false;
    return w(ctx,(uint8_t)((old & (uint8_t)~mask) | value));
}

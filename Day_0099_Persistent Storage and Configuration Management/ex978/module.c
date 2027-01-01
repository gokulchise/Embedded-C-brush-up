#include "module.h"

bool encode(Config c, uint8_t *out, size_t n)
{
    if (!out || n<4) return false;
    out[0]=(uint8_t)(c.a>>8); out[1]=(uint8_t)c.a;
    out[2]=(uint8_t)(c.b>>8); out[3]=(uint8_t)c.b;
    return true;
}
bool decode(const uint8_t *in, size_t n, Config *out)
{
    if (!in || !out || n!=4) return false;
    *out=(Config){(uint16_t)(((unsigned)in[0]<<8)|in[1]),
                  (uint16_t)(((unsigned)in[2]<<8)|in[3])};
    return true;
}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint16_t mv; } Voltage;
static bool decode(const uint8_t *b, size_t n, Voltage *out)
{
    if (!b || !out || n != 4U || b[0] != 0xA5U) return false;
    if ((uint8_t)(b[0] ^ b[1] ^ b[2]) != b[3]) return false;
    uint16_t v = (uint16_t)(((uint32_t)b[1] << 8) | b[2]);
    if (v > 5000U) return false;
    *out = (Voltage){v}; // Publish only a valid measurement.
    return true;
}

int main(void)
{
    unsigned valid = 0;
    for (uint32_t v = 0; v <= UINT16_MAX; ++v) {
        uint8_t b[] = {0xA5, (uint8_t)(v >> 8), (uint8_t)v, 0};
        b[3] = (uint8_t)(b[0] ^ b[1] ^ b[2]);
        Voltage out = {6000};
        bool ok = decode(b, sizeof b, &out);
        assert(ok == (v <= 5000U));
        assert(out.mv == (ok ? v : 6000U));
        valid += ok ? 1U : 0U;
        b[3] ^= 1U;
        out.mv = 6000;
        assert(!decode(b, sizeof b, &out) && out.mv == 6000U);
        assert(!decode(b, 3, &out));
    }
    assert(valid == 5001U);
    puts("65536 values and 65536 corrupted checks tested.");
    puts("5001 valid voltages; rejected outputs preserved.");
}

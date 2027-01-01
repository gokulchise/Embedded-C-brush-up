#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static bool convert(uint16_t raw, int16_t offset, uint16_t *out)
{
    if (!out || raw > 4095U || offset < -100 || offset > 100)
        return false;
    uint32_t mv = ((uint32_t)raw * 3300U + 2047U) / 4095U;
    int32_t corrected = (int32_t)mv + offset;
    if (corrected < 0 || corrected > 3300) return false;
    *out = (uint16_t)corrected;
    return true;
}

int main(void)
{
    for (unsigned raw = 0; raw <= 4095U; ++raw)
    for (int off = -100; off <= 100; ++off) {
        // Independent floating reference; no exact half-ties here.
        int ref = (int)((double)raw * 3300.0 / 4095.0 + 0.5);
        ref += off;
        uint16_t out = 9999;
        bool ok = convert((uint16_t)raw, (int16_t)off, &out);
        assert(ok == (ref >= 0 && ref <= 3300));
        assert(out == (ok ? (unsigned)ref : 9999U));
    }
    uint16_t out = 0;
    assert(convert(2048, 0, &out) && out == 1650);
    assert(!convert(4096, 0, &out));
    assert(!convert(0, -101, &out));
    puts("823296 ADC/calibration pairs verified.");
    printf("Midscale: %u mV\n", (unsigned)out);
}

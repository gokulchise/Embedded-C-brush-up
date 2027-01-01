#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint8_t seq, tick; } Sample;
static bool admit(Sample *last, Sample next, uint8_t now)
{
    uint8_t delta = (uint8_t)(next.seq - last->seq);
    uint8_t age = (uint8_t)(now - next.tick);
    if (delta == 0U || delta >= 128U || age > 10U) return false;
    *last = next;
    return true;
}

int main(void)
{
    unsigned accepted = 0;
    for (unsigned d = 0; d < 256U; ++d)
    for (unsigned a = 0; a < 256U; ++a) {
        Sample last = {250, 240};
        Sample next = {(uint8_t)(250U + d), (uint8_t)(3U - a)};
        bool ok = admit(&last, next, 3);
        bool expected = d >= 1U && d <= 127U && a <= 10U;
        assert(ok == expected);
        assert(last.seq == (ok ? next.seq : 250U));
        assert(last.tick == (ok ? next.tick : 240U));
        accepted += ok ? 1U : 0U;
    }
    assert(accepted == 1397U);
    puts("65536 ordering/freshness cases; 1397 accepted.");
}

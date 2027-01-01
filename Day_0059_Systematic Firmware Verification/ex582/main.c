#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static uint8_t update(uint8_t sum, const uint8_t *p, unsigned n)
{
    for (unsigned i = 0; i < n; ++i)
        sum = (uint8_t)(sum + p[i]);
    return sum;
}

int main(void)
{
    const uint8_t data[] = {1,2,3,4,5,6,7,8};
    unsigned reference = 0;
    for (unsigned i = 0; i < 8; ++i) reference += data[i];
    for (unsigned mask = 0; mask < 128; ++mask) {
        unsigned start = 0;
        uint8_t sum = 0;
        for (unsigned end = 1; end <= 8; ++end) {
            if (end == 8 || (mask & (1U << (end - 1U)))) {
                sum = update(sum, data + start, end - start);
                start = end;
            }
        }
        assert(sum == (uint8_t)reference);
    }
    printf("128 partitions; checksum = %u\n", reference);
}

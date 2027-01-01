#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static unsigned steps(uint32_t n)
{
    unsigned count = 0U;
    while (n != 0U) {
        n /= 2U;
        ++count;
    }
    return count;
}
int main(void)
{
    for (uint32_t n = 0U; n <= 65535U; ++n) {
        unsigned expected = 0U;
        // Independent test: locate the next power of two.
        uint32_t limit = 1U;
        while (limit <= n) {
            limit *= 2U;
            ++expected;
        }
        assert(steps(n) == expected);
    }
    assert(steps(UINT32_MAX) == 32U);
    printf("15: %u, 16: %u, UINT32_MAX: %u\n",
           steps(15U), steps(16U), steps(UINT32_MAX));
    puts("65537 cases passed.");
    return 0;
}

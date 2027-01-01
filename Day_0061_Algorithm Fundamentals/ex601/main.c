#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static uint32_t work(uint32_t n)
{
    uint32_t count = 0U;
    for (uint32_t k = n; k != 0U; k /= 2U) {
        for (uint32_t i = 0U; i < k; ++i) ++count;
    }
    return count;
}
static uint32_t ones(uint32_t n)
{
    uint32_t count = 0U;
    for (unsigned i = 0U; i < 32U; ++i)
        count += (n >> i) & 1U;
    return count;
}
int main(void)
{
    for (uint32_t n = 0U; n <= 4096U; ++n) {
        uint32_t c = work(n);
        assert(c == 2U * n - ones(n));
        assert(c >= n);
        if (n != 0U) assert(c < 2U * n);
    }
    printf("n=8: %lu; n=16: %lu\n",
           (unsigned long)work(8U), (unsigned long)work(16U));
    puts("4097 geometric-work cases passed.");
    return 0;
}

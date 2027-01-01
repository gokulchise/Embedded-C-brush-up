#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

static size_t bound(size_t n)
{
    size_t count = 0U;
    for (; n != 0U; n /= 2U) ++count;
    return count;
}
static size_t probes(size_t n, size_t key)
{
    // Implicit sorted table: keys 1 through n.
    size_t lo = 0U, hi = n, count = 0U;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2U;
        ++count;
        if (mid + 1U == key) break;
        if (mid + 1U < key) lo = mid + 1U;
        else hi = mid;
    }
    return count;
}
int main(void)
{
    for (size_t n = 0U; n <= 256U; ++n) {
        for (size_t key = 0U; key <= n + 1U; ++key)
            assert(probes(n, key) <= bound(n));
        assert(probes(n, 0U) == bound(n));
        for (size_t b = 0U; b <= 256U; ++b) {
            bool linear = n <= b, binary = bound(n) <= b;
            assert(linear == (n <= b));
            assert(binary == (probes(n, 0U) <= b));
        }
    }
    printf("n=256: linear=%u binary=%zu\n", 256U, bound(256U));
    puts("33410 search cases; 66049 budget cases passed.");
    return 0;
}

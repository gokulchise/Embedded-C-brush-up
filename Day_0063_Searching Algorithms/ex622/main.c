#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static size_t nearest(const uint16_t *a, size_t n, uint16_t k)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (a[m] < k) lo = m + 1; else hi = m;
    }
    if (lo == 0) return 0; /* Also sentinel for n=0. */
    if (lo == n) return n - 1;
    uint32_t left = (uint32_t)k - a[lo - 1];
    uint32_t right = (uint32_t)a[lo] - k;
    return left <= right ? lo - 1 : lo;
}
int main(void)
{
    const uint16_t a[] = {0, 100, 200, 400, UINT16_MAX};
    printf("Nearest to 300: %u\n", (unsigned)a[nearest(a, 5, 300)]);
    unsigned long cases = 0;
    for (uint32_t k = 0; k <= UINT16_MAX; ++k) {
        size_t best = 0;
        uint32_t distance = UINT32_MAX;
        for (size_t i = 0; i < 5; ++i) {
            uint32_t v = a[i];
            uint32_t d = v > k ? v - k : k - v;
            if (d < distance) { best = i; distance = d; }
        }
        assert(nearest(a, 5, (uint16_t)k) == best);
        ++cases;
    }
    assert(nearest(NULL, 0, 0) == 0);
    printf("Verified %lu targets and empty input.\n", cases);
}

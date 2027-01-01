#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t find(const unsigned *a, size_t n, unsigned key,
                   size_t *probes)
{
    size_t lo = 0U, hi = n;
    *probes = 0U;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2U;
        ++*probes;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1U;
        else hi = mid;
    }
    return n;
}
int main(void)
{
    unsigned a[256];
    for (size_t i = 0U; i < 256U; ++i) a[i] = (unsigned)i + 1U;
    for (size_t n = 1U; n <= 256U; ++n) {
        size_t total = 0U, p, bound = 0U;
        for (size_t k = n; k; k /= 2U) ++bound;
        for (size_t q = 0U; q < n; ++q) {
            assert(find(a, n, 0U, &p) == n && p == bound);
            total += p;
            assert(find(a, n, (unsigned)q + 1U, &p) == q);
            assert(p <= bound);
        }
        assert(total == n * bound);
        if (n == 8U || n == 16U) printf("n=%zu: %zu\n", n,total);
    }
    puts("65792 searches passed.");
    return 0;
}

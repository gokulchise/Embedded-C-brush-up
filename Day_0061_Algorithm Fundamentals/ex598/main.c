#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t find(const unsigned *a, size_t n, unsigned key,
                    size_t *comparisons)
{
    *comparisons = 0U;
    for (size_t i = 0U; i < n; ++i) {
        ++*comparisons;
        if (a[i] == key) return i;
    }
    return n; // Not-found sentinel.
}
int main(void)
{
    unsigned a[256];
    for (size_t i = 0U; i < 256U; ++i) a[i] = (unsigned)i;
    size_t c, total = 0U;
    for (size_t n = 1U; n <= 256U; ++n) {
        total = 0U;
        for (size_t i = 0U; i < n; ++i) {
            assert(find(a, n, (unsigned)i, &c) == i);
            assert(c == i + 1U);
            total += c;
        }
        assert(total == n * (n + 1U) / 2U);
        assert(find(a, n, 999U, &c) == n && c == n);
        if (n == 8U) printf("n=8 mean: %.1f\n", (double)total/8.0);
    }
    assert(find(a, 0U, 1U, &c) == 0U && c == 0U);
    puts("Best=1; worst=8 (n=8); 33153 test cases passed.");
    return 0;
}

#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t exp_lower(const int *a, size_t n, int key)
{
    if (n == 0 || a[0] >= key) return 0;
    size_t lo = 1, p = 1;
    while (p < n && a[p] < key) {
        lo = p + 1;
        p = p > n / 2 ? n : p * 2;
    }
    size_t hi = p < n ? p + 1 : n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (a[m] < key) lo = m + 1; else hi = m;
    }
    return lo;
}
int main(void)
{
    int a[128];
    for (size_t i = 0; i < 128; ++i) a[i] = (int)(i / 2);
    printf("First 7: %zu\n", exp_lower(a, 128, 7));
    unsigned cases = 0;
    for (size_t n = 0; n <= 128; ++n)
    for (int k = -1; k <= 64; ++k) {
        size_t p = 0;
        while (p < n && a[p] < k) ++p;
        assert(exp_lower(a, n, k) == p);
        ++cases;
    }
    printf("Verified %u exponential searches.\n", cases);
}

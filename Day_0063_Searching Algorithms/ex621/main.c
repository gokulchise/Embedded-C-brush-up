#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef struct { size_t first, end; } Range;
static size_t bound(const int *a, size_t n, int k, bool upper)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (a[m] < k || (upper && a[m] == k)) lo = m + 1;
        else hi = m;
    }
    return lo;
}
static Range equal_range(const int *a, size_t n, int k)
{
    return (Range){bound(a, n, k, false), bound(a, n, k, true)};
}
int main(void)
{
    const int a[] = {2, 4, 4, 4, 9};
    Range r = equal_range(a, 5, 4);
    printf("Range [%zu,%zu), count %zu\n", r.first, r.end,
           r.end - r.first);
    unsigned cases = 0;
    for (size_t n = 0; n <= 5; ++n)
    for (int k = 0; k <= 10; ++k) {
        r = equal_range(a, n, k);
        assert(r.first <= r.end && r.end <= n);
        for (size_t i = 0; i < n; ++i) {
            assert((i < r.first) == (a[i] < k));
            assert((i >= r.end) == (a[i] > k));
        }
        ++cases;
    }
    printf("Verified %u equal ranges.\n", cases);
}

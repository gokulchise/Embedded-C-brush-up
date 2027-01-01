#include <assert.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>

static size_t upper(const int *a, size_t n, int key)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (a[m] <= key) lo = m + 1;
        else hi = m;
    }
    return lo;
}

int main(void)
{
    const int a[] = {INT_MIN, 1, 3, 3, INT_MAX};
    printf("upper(3)=%zu; upper(INT_MAX)=%zu\n",
           upper(a, 5, 3), upper(a, 5, INT_MAX));
    unsigned cases = 0;
    for (int x = 0; x <= 4; ++x)
    for (int y = x; y <= 4; ++y)
    for (int z = y; z <= 4; ++z) {
        const int b[] = {x, y, z};
        for (size_t n = 0; n <= 3; ++n)
        for (int k = -1; k <= 5; ++k) {
            size_t p = 0;
            while (p < n && b[p] <= k) ++p;
            assert(upper(b, n, k) == p);
            ++cases;
        }
    }
    assert(upper(a, 5, INT_MIN) == 1);
    assert(upper(a, 5, INT_MAX) == 5);
    printf("Verified %u cases plus two limits.\n", cases);
}

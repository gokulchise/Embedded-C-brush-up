#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t descending(const int *a, size_t n, int key)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (a[m] > key) lo = m + 1;
        else hi = m;
    }
    return lo;
}
int main(void)
{
    const int a[] = {90, 70, 70, 30};
    printf("First <= 70: %zu\n", descending(a, 4, 70));
    unsigned cases = 0;
    for (int x = 0; x <= 5; ++x)
    for (int y = 0; y <= x; ++y)
    for (int z = 0; z <= y; ++z) {
        const int b[] = {x, y, z};
        for (size_t n = 0; n <= 3; ++n)
        for (int k = -1; k <= 6; ++k) {
            size_t p = 0;
            while (p < n && b[p] > k) ++p;
            assert(descending(b, n, k) == p);
            ++cases;
        }
    }
    printf("Verified %u descending boundaries.\n", cases);
}

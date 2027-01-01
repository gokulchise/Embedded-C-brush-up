#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t lower(const int *a, size_t n, int key)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (a[m] < key) lo = m + 1;
        else hi = m;
    }
    return lo;
}

int main(void)
{
    const int a[] = {1, 3, 3, 7};
    printf("lower(3)=%zu; lower(4)=%zu\n",
           lower(a, 4, 3), lower(a, 4, 4));
    unsigned cases = 0;
    for (int x = 0; x <= 4; ++x)
    for (int y = x; y <= 4; ++y)
    for (int z = y; z <= 4; ++z) {
        const int b[] = {x, y, z};
        for (size_t n = 0; n <= 3; ++n)
        for (int k = -1; k <= 5; ++k) {
            size_t p = 0;
            while (p < n && b[p] < k) ++p;
            assert(lower(b, n, k) == p);
            ++cases;
        }
    }
    printf("Verified %u lower-bound cases.\n", cases);
}

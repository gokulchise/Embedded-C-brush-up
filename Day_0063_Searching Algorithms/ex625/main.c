#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t rotated(const int *a, size_t n, int k)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (a[m] == k) return m;
        if (a[lo] <= a[m]) { /* Sorted left side. */
            if (a[lo] <= k && k < a[m]) hi = m;
            else lo = m + 1;
        } else {             /* Sorted right side. */
            if (a[m] < k && k <= a[hi - 1]) lo = m + 1;
            else hi = m;
        }
    }
    return n;
}
int main(void)
{
    int a[32];
    unsigned long cases = 0;
    for (size_t n = 1; n <= 32; ++n)
    for (size_t r = 0; r < n; ++r) {
        for (size_t i = 0; i < n; ++i)
            a[i] = (int)((i + r) % n) * 2;
        for (int k = -1; k <= 64; ++k) {
            size_t expected = n;
            for (size_t i = 0; i < n; ++i)
                if (a[i] == k) expected = i;
            assert(rotated(a, n, k) == expected);
            ++cases;
        }
    }
    const int b[] = {7, 9, 1, 3, 5};
    printf("Key 9: %zu\n", rotated(b, 5, 9));
    assert(rotated(NULL, 0, 1) == 0);
    printf("Verified %lu rotated searches and empty input.\n", cases);
}

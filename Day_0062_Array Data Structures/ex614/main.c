#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static void reverse(unsigned *a, size_t lo, size_t hi)
{
    while (lo < hi) {
        --hi;
        if (lo >= hi) break;
        unsigned tmp = a[lo];
        a[lo++] = a[hi];
        a[hi] = tmp;
    }
}
static void rotate(unsigned *a, size_t n, size_t k)
{
    if (n == 0) return;
    k %= n;
    if (k == 0) return;
    reverse(a, 0, k);
    reverse(a, k, n);
    reverse(a, 0, n);
}
int main(void)
{
    rotate(NULL, 0, 99);
    for (size_t n = 1; n <= 32; ++n) {
        for (size_t k = 0; k <= 64; ++k) {
            unsigned a[32];
            for (size_t i = 0; i < n; ++i) a[i] = (unsigned)i;
            rotate(a, n, k);
            for (size_t i = 0; i < n; ++i)
                assert(a[i] == (i + k) % n);
        }
    }
    puts("2080 nonempty length/rotation cases passed.");
    return 0;
}

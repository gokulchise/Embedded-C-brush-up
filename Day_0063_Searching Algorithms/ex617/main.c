#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t find(const int *a, size_t n, int key)
{
    for (size_t i = 0; i < n; ++i) {
        if (a[i] == key) return i; /* First match. */
    }
    return n;
}

int main(void)
{
    int a[4] = {9, 4, 9, 7};
    printf("First 9: %zu; missing 8: %zu\n",
           find(a, 4, 9), find(a, 4, 8));
    unsigned cases = 0;
    /* Every four-element binary array and all prefix lengths. */
    for (unsigned mask = 0; mask < 16U; ++mask) {
        for (size_t i = 0; i < 4; ++i)
            a[i] = (int)((mask >> i) & 1U);
        for (size_t n = 0; n <= 4; ++n) {
            for (int key = 0; key <= 2; ++key) {
                size_t p = find(a, n, key);
                assert(p <= n);
                for (size_t i = 0; i < p; ++i) assert(a[i] != key);
                if (p < n) assert(a[p] == key);
                ++cases;
            }
        }
    }
    printf("Verified %u first-match cases.\n", cases);
}

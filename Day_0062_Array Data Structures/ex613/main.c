#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static size_t compact(unsigned *a, size_t n, unsigned limit)
{
    size_t w = 0;
    for (size_t r = 0; r < n; ++r) {
        if (a[r] >= limit) a[w++] = a[r];
    }
    return w;
}
int main(void)
{
    // Enumerate every keep/drop pattern for eight positions.
    for (unsigned mask = 0; mask < 256; ++mask) {
        unsigned a[8], expected[8];
        size_t count = 0;
        for (size_t i = 0; i < 8; ++i) {
            a[i] = (unsigned)i + (((mask >> i) & 1U) ? 10U : 0U);
            if (a[i] >= 10) expected[count++] = a[i];
        }
        size_t n = compact(a, 8, 10);
        assert(n == count);
        for (size_t i = 0; i < n; ++i) assert(a[i] == expected[i]);
    }
    unsigned a[] = {3,8,2,9,7};
    size_t n = compact(a, 5, 7);
    printf("Kept %zu: %u %u %u\n", n, a[0], a[1], a[2]);
    assert(compact(NULL, 0, 7) == 0);
    puts("256 keep/drop patterns passed.");
    return 0;
}

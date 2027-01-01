#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static bool lookup(const uint16_t *a, size_t n, size_t i,
                   uint16_t *out, size_t *reads)
{
    *reads = 0U;
    if (!a || !out || i >= n) return false;
    *out = a[i]; // Exactly one element access.
    ++*reads;
    return true;
}
int main(void)
{
    uint16_t a[1024] = {0};
    a[3] = 42U;
    size_t reads;
    uint16_t out = 99U;
    for (size_t n = 1U; n <= 1024U; ++n) {
        for (size_t i = 0U; i <= n; ++i) {
            bool ok = lookup(a, n, i, &out, &reads);
            assert(ok == (i < n));
            assert(reads == (i < n ? 1U : 0U));
            if (ok) assert(out == a[i]);
        }
    }
    assert(lookup(a, 4U, 3U, &out, &reads));
    printf("n=4: value=%u, reads=%zu\n", (unsigned)out, reads);
    assert(lookup(a, 1024U, 3U, &out, &reads));
    printf("n=1024: reads=%zu\n", reads);
    assert(!lookup(a, 4U, 4U, &out, &reads));
    assert(out == 42U && reads == 0U);
    puts("525824 index cases passed; invalid output preserved.");
    return 0;
}

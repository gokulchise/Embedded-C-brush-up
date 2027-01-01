#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

typedef struct { uint64_t sum; uint16_t min, max; } Stats;
static bool stats(const uint16_t *a, size_t n, Stats *out)
{
    if (!a || !out || n == 0 || n > UINT64_MAX / UINT16_MAX)
        return false;
    Stats s = {0, a[0], a[0]};
    for (size_t i = 0; i < n; ++i) {
        s.sum += a[i];
        if (a[i] < s.min) s.min = a[i];
        if (a[i] > s.max) s.max = a[i];
    }
    *out = s;
    return true;
}
int main(void)
{
    uint16_t a[] = {7, 2, 9, 2};
    Stats s = {0};
    assert(stats(a, 4, &s));
    printf("Sum=%llu min=%u max=%u\n", (unsigned long long)s.sum,
           (unsigned)s.min, (unsigned)s.max);
    assert(!stats(a, 0, &s) && s.sum == 20);
    for (unsigned x = 0; x < 16; ++x)
        for (unsigned y = 0; y < 16; ++y) {
            uint16_t b[] = {(uint16_t)x, (uint16_t)y};
            assert(stats(b, 2, &s) && s.sum == x + y);
            assert(s.min == (x < y ? x : y));
            assert(s.max == (x > y ? x : y));
        }
    puts("256 two-sample combinations passed.");
    return 0;
}

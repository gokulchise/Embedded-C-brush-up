#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t tick; uint16_t mv; } Sample;
typedef struct { size_t first, end; } Range;

/* Sorted timestamps, with duplicate ticks allowed. */
static size_t boundary(const Sample *a, size_t n,
                       uint32_t k, bool upper)
{
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        uint32_t t = a[m].tick;
        if (t < k || (upper && t == k)) lo = m + 1;
        else hi = m;
    }
    return lo;
}
static bool query(const Sample *a, size_t n, uint32_t start,
                  uint32_t end, Range *out)
{
    if (start > end) return false;
    Range r = {boundary(a, n, start, false),
               boundary(a, n, end, true)};
    *out = r; /* Publish only a validated view. */
    return true;
}
int main(void)
{
    const Sample demo[] = {{10,100},{20,200},{20,210},
                            {30,300},{40,400}};
    Range r;
    assert(query(demo, 5, 20, 30, &r));
    printf("Range [%zu,%zu), count %zu\n", r.first, r.end,
           r.end - r.first);
    /* All nondecreasing triples from six timestamp values. */
    unsigned long cases = 0;
    for (uint32_t x = 0; x <= 5; ++x)
    for (uint32_t y = x; y <= 5; ++y)
    for (uint32_t z = y; z <= 5; ++z) {
        const Sample a[] = {{x,10},{y,20},{z,30}};
        for (size_t n = 0; n <= 3; ++n)
        for (uint32_t s = 0; s <= 6; ++s)
        for (uint32_t e = 0; e <= 6; ++e) {
             r = (Range){99, 99};
             bool ok = query(a, n, s, e, &r);
             assert(ok == (s <= e));
             if (!ok) {
                 assert(r.first == 99 && r.end == 99);
             } else {
                 size_t first = 0, end = 0;
                 for (size_t i = 0; i < n; ++i) {
                     if (a[i].tick < s) ++first;
                     if (a[i].tick <= e) ++end;
                 }
                 assert(r.first == first && r.end == end);
                 for (size_t i = 0; i < n; ++i)
                     assert((i >= r.first && i < r.end) ==
                            (a[i].tick >= s && a[i].tick <= e));
             }
             ++cases;
        }
    }
    printf("Verified %lu interval requests.\n", cases);
}

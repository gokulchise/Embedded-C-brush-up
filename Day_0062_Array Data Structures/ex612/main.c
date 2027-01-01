#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum { CAP = 8 };
typedef struct { int a[CAP]; size_t len; } List;
static bool remove_fast(List *s, size_t p, int *out)
{
    if (!s || !out || s->len > CAP || p >= s->len) return false;
    int removed = s->a[p];
    size_t last = s->len - 1;
    if (p != last) s->a[p] = s->a[last];
    --s->len;
    *out = removed;
    return true;
}
int main(void)
{
    for (size_t n = 1; n <= CAP; ++n) {
        for (size_t p = 0; p < n; ++p) {
            List s = {{0}, n};
            for (size_t i = 0; i < n; ++i) s.a[i] = (int)i;
            int removed = -1;
            assert(remove_fast(&s, p, &removed));
            assert(removed == (int)p && s.len == n-1);
            unsigned mask = 0;
            for (size_t i = 0; i < s.len; ++i)
                mask |= 1U << (unsigned)s.a[i];
            assert(mask == (((1U << n)-1U) & ~(1U << p)));
        }
    }
    puts("36 unordered deletion cases passed.");
    return 0;
}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum { CAP = 8 };
typedef struct { int a[CAP]; size_t len; } List;
static bool insert(List *s, size_t p, int value)
{
    if (!s || s->len >= CAP || p > s->len) return false;
    for (size_t i = s->len; i > p; --i)
        s->a[i] = s->a[i - 1]; // Shift backward.
    s->a[p] = value;
    ++s->len;
    return true;
}
int main(void)
{
    for (size_t n = 0; n < CAP; ++n) {
        for (size_t p = 0; p <= n; ++p) {
            List s = {{0}, n};
            for (size_t i = 0; i < n; ++i) s.a[i] = (int)i;
            assert(insert(&s, p, 99) && s.len == n + 1);
            for (size_t i = 0; i < s.len; ++i) {
                int want = i == p ? 99 : (int)(i < p ? i : i-1);
                assert(s.a[i] == want);
            }
        }
    }
    List s = {{10,20,30}, 3};
    assert(insert(&s, 1, 15));
    assert(!insert(&s, 5, 77));
    printf("Inserted: %d %d %d %d\n", s.a[0], s.a[1], s.a[2], s.a[3]);
    puts("36 valid insertion positions passed.");
    return 0;
}

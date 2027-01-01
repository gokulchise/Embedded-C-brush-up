#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum { CAP = 8 };
typedef struct { int a[CAP]; size_t len; } List;
static bool erase(List *s, size_t p, int *removed)
{
    if (!s || !removed || s->len > CAP || p >= s->len)
        return false;
    int value = s->a[p];
    for (size_t i = p + 1; i < s->len; ++i)
        s->a[i - 1] = s->a[i];
    --s->len;
    *removed = value;
    return true;
}
int main(void)
{
    for (size_t n = 1; n <= CAP; ++n) {
        for (size_t p = 0; p < n; ++p) {
            List s = {{0}, n};
            for (size_t i = 0; i < n; ++i) s.a[i] = (int)i;
            int value = -1;
            assert(erase(&s, p, &value) && value == (int)p);
            assert(s.len == n - 1);
            for (size_t i = 0; i < s.len; ++i)
                assert(s.a[i] == (int)(i < p ? i : i + 1));
            assert(!erase(&s, s.len, &value));
            assert(value == (int)p);
        }
    }
    puts("36 valid deletion positions passed.");
    puts("Invalid deletion preserves the output.");
    return 0;
}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum { CAP = 8 };
typedef struct { int a[CAP]; size_t len; } List;
static bool insert_many(List *s, size_t p, const int *src, size_t m)
{
    if (!s || s->len > CAP || p > s->len || m > CAP - s->len)
        return false;
    if (m == 0) return true;
    if (!src) return false;
    memmove(s->a + p + m, s->a + p, (s->len-p)*sizeof(int));
    memcpy(s->a + p, src, m*sizeof(int));
    s->len += m;
    return true;
}
int main(void)
{
    const int src[CAP] = {100,101,102,103,104,105,106,107};
    size_t cases = 0;
    for (size_t n = 0; n <= CAP; ++n) {
        for (size_t p = 0; p <= n; ++p) {
            for (size_t m = 0; m <= CAP; ++m) {
                List s = {{0}, n};
                for (size_t i = 0; i < n; ++i) s.a[i] = (int)i;
                bool ok = insert_many(&s, p, src, m);
                assert(ok == (m <= CAP-n));
                assert(s.len == (ok ? n+m : n));
                for (size_t i = 0; i < s.len; ++i) {
                    int want = !ok || i < p ? (int)i :
                         i < p+m ? src[i-p] : (int)(i-m);
                    assert(s.a[i] == want);
                }
                ++cases;
            }
        }
    }
    printf("%zu bulk insertion cases passed.\n", cases);
    return 0;
}

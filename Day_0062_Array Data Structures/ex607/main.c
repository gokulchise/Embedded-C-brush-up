#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

static bool offset(size_t n, size_t i, size_t *out)
{
    if (!out || i >= n || n > SIZE_MAX / sizeof(uint16_t))
        return false;
    *out = i * sizeof(uint16_t);
    return true;
}
int main(void)
{
    uint16_t a[64] = {0};
    size_t checked = 0U;
    for (size_t n = 0; n <= 64; ++n) {
        for (size_t i = 0; i <= n; ++i) {
            size_t pos = SIZE_MAX;
            assert(offset(n, i, &pos) == (i < n));
            if (i < n) {
                assert(pos == (size_t)(&a[i] - a) * sizeof(a[0]));
            } else assert(pos == SIZE_MAX);
            ++checked;
        }
    }
    size_t pos = 0U;
    assert(offset(4, 3, &pos));
    printf("Index 3 offset: %zu bytes\n", pos);
    printf("%zu index/extent cases passed.\n", checked);
    return 0;
}

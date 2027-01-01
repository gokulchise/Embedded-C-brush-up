#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { int32_t cc; } Temperature;
typedef struct { const Temperature *data; size_t count; } View;

static bool maximum(View v, Temperature *out)
{
    if (v.count == 0U || v.data == NULL) return false;
    Temperature best = v.data[0];
    for (size_t i = 1; i < v.count; ++i) {
        if (v.data[i].cc > best.cc) best = v.data[i];
    }
    *out = best;
    return true;
}

int main(void)
{
    for (int32_t a = -8; a <= 8; ++a)
        for (int32_t b = -8; b <= 8; ++b)
            for (int32_t c = -8; c <= 8; ++c) {
                const Temperature data[] = {{a}, {b}, {c}};
                Temperature out = {0};
                int32_t ref = a > b ? a : b;
                if (c > ref) ref = c;
                assert(maximum((View){data, 3}, &out));
                assert(out.cc == ref);
            }
    Temperature out = {42};
    assert(!maximum((View){NULL, 0}, &out));
    assert(out.cc == 42);
    puts("4913 maximum cases; empty view rejected");
    return 0;
}

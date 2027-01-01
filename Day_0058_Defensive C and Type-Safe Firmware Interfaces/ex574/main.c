#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t mv; } Voltage;
typedef bool (*LegacyRead)(void *, int32_t *);
typedef bool (*TypedRead)(void *, Voltage *);
typedef struct { LegacyRead read; void *ctx; } Adapter;
typedef struct { int32_t uv; bool ok; } Mock;

static bool legacy(void *ctx, int32_t *out)
{
    const Mock *m = ctx;
    *out = m->uv; /* May write even on failure. */
    return m->ok;
}

static bool adapted(void *ctx, Voltage *out)
{
    const Adapter *a = ctx;
    int32_t raw = 0;
    if (!a->read(a->ctx, &raw)) return false;
    if (raw < 0 || raw > 5000000) return false;
    *out = (Voltage){(uint32_t)raw / 1000U};
    return true;
}

int main(void)
{
    Mock m = {2500000, true};
    Adapter a = {legacy, &m};
    TypedRead read = adapted;
    for (int32_t uv = -1000; uv <= 5001000; uv += 1000) {
        for (unsigned ok = 0; ok < 2U; ++ok) {
            m = (Mock){uv, ok != 0U};
            Voltage v = {9999};
            bool valid = ok != 0U && uv >= 0 && uv <= 5000000;
            assert(read(&a, &v) == valid);
            assert(v.mv == (valid ? (uint32_t)uv/1000U : 9999U));
        }
    }
    puts("10006 callback/unit cases verified");
    return 0;
}

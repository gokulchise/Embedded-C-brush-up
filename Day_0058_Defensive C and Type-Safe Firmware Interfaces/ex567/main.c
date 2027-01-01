#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t mv; } Millivolts;
typedef struct { uint32_t ma; } Milliamps;

static bool high(Millivolts v, Millivolts limit)
{
    return v.mv >= limit.mv;
}

int main(void)
{
    Millivolts limit = { .mv = 5000U };
    Milliamps current = { .ma = 120U };
    for (uint32_t v = 0; v <= 10000U; ++v) {
        Millivolts sample = { .mv = v };
        assert(high(sample, limit) == (v >= 5000U));
    }
#ifdef BAD_CALL
    /* Deliberately incompatible: compile-only negative test. */
    (void)high(current, limit);
#endif
    printf("10001 voltage tests passed; current=%u mA\n",
           (unsigned)current.ma);
    return 0;
}

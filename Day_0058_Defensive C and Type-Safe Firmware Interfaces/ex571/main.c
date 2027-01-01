#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef enum { TEMP, VOLT } Kind;
typedef struct {
    Kind kind;
    union { int32_t cc; uint32_t mv; } value;
} Measurement;

static bool alarm(Measurement m, bool *out)
{
    switch (m.kind) {
    case TEMP: *out = m.value.cc >= 4000; return true;
    case VOLT: *out = m.value.mv >= 5000U; return true;
    default: return false;
    }
}

int main(void)
{
    for (int32_t x = -4000; x <= 10000; ++x) {
        bool a = false;
        Measurement m = {.kind=TEMP, .value.cc=x};
        assert(alarm(m, &a) && a == (x >= 4000));
    }
    for (uint32_t x = 0; x <= 10000U; ++x) {
        bool a = false;
        Measurement m = {.kind=VOLT, .value.mv=x};
        assert(alarm(m, &a) && a == (x >= 5000U));
    }
    Measurement unknown = {.kind=(Kind)2, .value.mv=0};
    bool a = true;
    assert(!alarm(unknown, &a) && a);
    puts("24002 typed readings verified; unknown tag rejected");
    return 0;
}

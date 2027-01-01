#include <assert.h>
#include <stdint.h>
#include <stdio.h>

typedef struct { uint32_t mv; } Voltage;
typedef struct { uint32_t ma; } Current;
static uint32_t read_voltage(const Voltage *p) { return p->mv; }
static uint32_t read_current(const Current *p) { return p->ma; }

#define READ(p) _Generic((p), const Voltage *: read_voltage, \
                         const Current *: read_current)(p)

int main(void)
{
    const Voltage v[] = {{100}, {200}};
    const Current i = {30};
    const Voltage *p = v;
    /* Controlling expression is not evaluated. */
    assert(READ(p++) == 100U);
    assert(p == &v[1]);
    assert(READ(p) == 200U);
    assert(READ(&i) == 30U);
#ifdef BAD_CALL
    const uint32_t wrong = 123U;
    (void)READ(&wrong);
#endif
    puts("Typed dispatch passed; pointer incremented once");
    return 0;
}

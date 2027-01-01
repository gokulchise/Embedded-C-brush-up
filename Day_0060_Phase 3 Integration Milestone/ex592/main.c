#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint32_t token; bool pending, want, known, actual;
} Actuator;
static bool request(Actuator *a, bool on)
{
    if (a->pending || a->token == UINT32_MAX) return false;
    ++a->token; a->pending = true; a->want = on; a->known = false;
    return true;
}
static bool ack(Actuator *a, uint32_t token, bool on)
{
    if (!a->pending || token != a->token || on != a->want)
        return false;
    a->actual = on; a->known = true; a->pending = false;
    return true;
}
static void timeout(Actuator *a)
{
    if (a->pending) { a->pending = false; a->known = false; }
}
int main(void)
{
    Actuator a = {0};
    for (unsigned i = 0; i < 1000; ++i) {
        bool want = (i % 2U) != 0U;
        assert(request(&a, want) && !a.known);
        assert(!request(&a, !want));
        assert(!ack(&a, a.token - 1U, want));
        assert(!ack(&a, a.token, !want));
        if (i % 2U == 0U) {
            timeout(&a); assert(!a.known && !a.pending);
            assert(!ack(&a, a.token, want));
        } else {
            assert(ack(&a, a.token, want) && a.known && a.actual);
        }
    }
    a.token = UINT32_MAX; assert(!request(&a, false));
    puts("1000 command lifecycles; stale/mismatch ACKs rejected.");
}

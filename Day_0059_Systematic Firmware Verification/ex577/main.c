#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

enum { SELECT = 1, SEND, RELEASE, CAP = 4 };
typedef struct { unsigned e[CAP], n; bool lost; } Trace;

static void record(Trace *t, unsigned event)
{
    if (t->n == CAP) { t->lost = true; return; }
    t->e[t->n++] = event;
}

static bool matches(const Trace *t)
{
    const unsigned expected[] = {SELECT, SEND, RELEASE};
    if (t->lost || t->n != 3U) return false;
    for (unsigned i = 0; i < 3U; ++i)
        if (t->e[i] != expected[i]) return false;
    return true;
}

int main(void)
{
    unsigned accepted = 0;
    for (unsigned a = 1; a <= 3; ++a)
    for (unsigned b = 1; b <= 3; ++b)
    for (unsigned c = 1; c <= 3; ++c) {
        Trace t = {0};
        record(&t, a); record(&t, b); record(&t, c);
        accepted += matches(&t) ? 1U : 0U;
    }
    assert(accepted == 1U);
    Trace t = {0};
    for (unsigned i = 0; i < 5; ++i) record(&t, SEND);
    assert(t.lost && !matches(&t));
    puts("27 traces: one accepted; overflow rejected.");
}

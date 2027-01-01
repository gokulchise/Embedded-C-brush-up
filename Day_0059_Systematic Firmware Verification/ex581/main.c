#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

static bool output(bool safe, bool request,
                   unsigned step, unsigned delay)
{
    return safe && request && step >= delay;
}

int main(void)
{
    unsigned good = 0;
    for (unsigned delay = 0; delay <= 5; ++delay) {
        bool reached = false;
        for (unsigned step = 0; step <= 3; ++step) {
            assert(!output(false, true, step, delay));
            assert(!output(true, false, step, delay));
            reached |= output(true, true, step, delay);
        }
        assert(reached == (delay <= 3U));
        if (reached) ++good;
    }
    assert(good == 4U);
    puts("Safety passed; four of six delays meet progress bound.");
}

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef enum { PENDING, FULFILLED, VIOLATED } State;
typedef struct { uint8_t start; State state; } Monitor;

static void observe(Monitor *m, uint8_t now, bool response)
{
    if (m->state != PENDING) return;
    uint8_t age = (uint8_t)(now - m->start);
    if (age > 5U) m->state = VIOLATED;
    else if (response) m->state = FULFILLED;
}

int main(void)
{
    for (unsigned t = 0; t < 256; ++t)
    for (unsigned delay = 0; delay < 256; ++delay) {
        Monitor m = {(uint8_t)t, PENDING};
        observe(&m, (uint8_t)(t + delay), true);
        assert(m.state == (delay <= 5U ? FULFILLED : VIOLATED));
    }
    Monitor m = {254, PENDING};
    observe(&m, 4, false); /* Six ticks elapsed. */
    observe(&m, 5, true);
    assert(m.state == VIOLATED);
    puts("65536 response deadlines verified; violation retained.");
}

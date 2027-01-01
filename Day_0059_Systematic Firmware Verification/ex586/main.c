#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
typedef enum { IDLE, RUN, FAULT } State;
typedef enum { START, STOP, TRIP, RESET } Event;

static State step(State s, Event e)
{
    if (e == TRIP) return FAULT;
    if (s == FAULT) return e == RESET ? IDLE : FAULT;
    if (e == STOP) return IDLE;
    if (e == START) return RUN;
    return s;
}

static bool requested(State s) { return s == RUN; }

int main(void)
{
    /* Rows are states; columns are START, STOP, TRIP, RESET. */
    const State ref[3][4] = {
        {RUN, IDLE, FAULT, IDLE},
        {RUN, IDLE, FAULT, RUN},
        {FAULT, FAULT, FAULT, IDLE}
    };
    unsigned transitions = 0;
    for (unsigned history = 0; history < 4096; ++history) {
        unsigned digits = history;
        State actual = IDLE, expected = IDLE;
        for (unsigned i = 0; i < 6; ++i) {
            Event e = (Event)(digits % 4U);
            digits /= 4U;
            actual = step(actual, e);
            expected = ref[expected][e];
            assert(actual == expected);
            assert(requested(actual) == (expected == RUN));
            if (e == TRIP) assert(!requested(actual));
            ++transitions;
        }
    }
    assert(transitions == 24576U);
    printf("4096 histories, %u transitions passed.\n", transitions);
}

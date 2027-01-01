#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

enum Event { START, STOP, GOOD, HIGH, INVALID, RESET, WAIT, EVENTS };
typedef struct {
    bool active, valid, fault;
    unsigned mv, tick, high;
} Service;
static void dispatch(Service *s, enum Event e, unsigned now)
{
    if (e == START && !s->active) {
        s->active = true; s->valid = false; s->high = 0;
    } else if (e == STOP) {
        s->active = false; s->valid = false; s->high = 0;
    } else if (e == RESET && !s->active) {
        s->fault = false;
    } else if (s->active && (e == GOOD || e == HIGH)) {
        s->valid = true; s->tick = now;
        s->mv = e == HIGH ? 3100U : 2500U;
        if (s->mv >= 3000U) {
            if (s->high < 3U) ++s->high;
            if (s->high == 3U) s->fault = true;
        } else s->high = 0;
    }
    // INVALID and WAIT do not modify cached measurement state.
}
static bool output(const Service *s, unsigned now)
{
    return s->active && s->valid && now - s->tick <= 2U &&
           s->mv < 3000U && !s->fault;
}

// Independent reference: latest accepted event, high-count FSM,
// activity and fault. The measurement itself is not stored.
typedef struct { bool on, latch; int last; unsigned run, at; } Ref;
static void model(Ref *r, enum Event e, unsigned now)
{
    switch (e) {
    case START:
        if (!r->on) { r->on = true; r->last = -1; r->run = 0; }
        break;
    case STOP: r->on = false; r->last = -1; r->run = 0; break;
    case RESET: if (!r->on) r->latch = false; break;
    case GOOD:
        if (r->on) { r->last = GOOD; r->at = now; r->run = 0; }
        break;
    case HIGH:
        if (r->on) {
            const unsigned next[] = {1,2,3,3};
            r->run = next[r->run]; r->last = HIGH; r->at = now;
            if (r->run == 3U) r->latch = true;
        }
        break;
    default: break;
    }
}
static void check(const Service *s, const Ref *r, unsigned now)
{
    bool expected = r->on && !r->latch && r->last == GOOD &&
                    now <= r->at + 2U;
    assert(s->active == r->on && s->fault == r->latch);
    assert(s->valid == (r->last != -1) && s->high == r->run);
    if (s->valid) {
        assert(s->tick == r->at);
        assert(s->mv == (r->last == GOOD ? 2500U : 3100U));
    }
    assert(output(s, now) == expected);
    if (output(s, now)) assert(!s->fault && s->active && s->valid);
}
int main(void)
{
    // 7^6 histories; tick increases by one per event.
    for (unsigned h = 0; h < 117649U; ++h) {
        Service s = {0}; Ref r = {.last = -1}; unsigned x = h;
        for (unsigned now = 0; now < 6; ++now) {
            enum Event e = (enum Event)(x % EVENTS); x /= EVENTS;
            dispatch(&s, e, now); model(&r, e, now);
            check(&s, &r, now);
        }
        check(&s, &r, 8); // Silence: all cached samples are stale.
        assert(!output(&s, 8));
    }
    Service s = {0};
    dispatch(&s, START, 0); dispatch(&s, GOOD, 1);
    assert(output(&s, 3) && !output(&s, 4));
    for (unsigned t = 4; t < 7; ++t) dispatch(&s, HIGH, t);
    assert(s.fault && !output(&s, 6));
    dispatch(&s, RESET, 7); assert(s.fault);
    dispatch(&s, STOP, 8); dispatch(&s, RESET, 9);
    assert(!s.fault && !output(&s, 9));
    puts("117649 histories; 705894 event transitions checked.");
    puts("117649 extra silence checks; directed recovery passed.");
}

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef enum { IDLE, RUN, FAULT } Mode;
typedef struct { Mode mode; uint8_t flags; } Status;

static bool decode(uint8_t id, uint8_t flags, Status *out)
{
    Mode mode;
    switch (id) {
    case 10: mode = IDLE; break;
    case 20: mode = RUN; break;
    case 30: mode = FAULT; break;
    default: return false;
    }
    if ((flags & 0xFCU) != 0U) return false;
    *out = (Status){mode, flags};
    return true;
}

int main(void)
{
    for (unsigned id = 0; id < 256U; ++id) {
        for (unsigned f = 0; f < 256U; ++f) {
            Status s = {FAULT, 3};
            bool expected = (id==10U || id==20U || id==30U)
                            && f <= 3U;
            assert(decode((uint8_t)id, (uint8_t)f, &s)
                   == expected);
            if (expected) {
                assert(s.mode == (id==10U ? IDLE :
                                  id==20U ? RUN : FAULT));
                assert(s.flags == f);
            } else assert(s.mode == FAULT && s.flags == 3);
        }
    }
    puts("65536 mode/flag pairs verified; 12 accepted");
    return 0;
}

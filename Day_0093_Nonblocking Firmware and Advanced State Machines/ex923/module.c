#include "module.h"

State dispatch(State s, Event e)
{
    if (s==RUN || s==PAUSE) {
        if (e==TRIP) return FAULT;
        if (e==STOP) return OFF;
        if (s==RUN && e==SUSPEND) return PAUSE;
        if (s==PAUSE && e==RESUME) return RUN;
    }
    if (s==OFF && e==START) return RUN;
    if (s==FAULT && e==RESET) return OFF;
    return s;
}

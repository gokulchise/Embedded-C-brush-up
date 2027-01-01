#include "module.h"

bool start(Job *j, uint32_t now, uint32_t duration)
{
    if (j->state == WAIT || !duration || duration > INT32_MAX) return false;
    *j = (Job){WAIT, now, duration};
    return true;
}
State poll(Job *j, uint32_t now, bool complete)
{
    if (j->state == WAIT) {
        if (complete) j->state = DONE;
        else if (now - j->start >= j->duration) j->state = TIMEOUT;
    }
    return j->state;
}

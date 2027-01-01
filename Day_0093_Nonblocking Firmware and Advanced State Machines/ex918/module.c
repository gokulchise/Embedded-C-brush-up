#include "module.h"

bool sample(Debounce *d, bool raw, uint32_t now)
{
    if (raw != d->candidate) { d->candidate=raw; d->since=now; }
    if (d->stable != d->candidate && now-d->since >= 3U) {
        d->stable=d->candidate; return true;
    }
    return false;
}

#include "module.h"

void request(Drive *d, Direction v, uint32_t now)
{
    if (v!=OFF && v!=FWD && v!=REV) return;
    d->requested=v;
    if (d->actual!=OFF && d->actual!=v) { d->actual=OFF; d->since=now; d->waiting=true; }
}
void step(Drive *d, uint32_t now)
{
    if (d->waiting) { if (now-d->since<3U) return; d->waiting=false; }
    d->actual=d->requested;
}

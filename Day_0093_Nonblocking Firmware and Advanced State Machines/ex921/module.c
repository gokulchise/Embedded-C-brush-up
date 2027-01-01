#include "module.h"

State step(Retry *r, uint32_t now, Attempt f, void *ctx)
{
    if (r->state!=PENDING || now-r->stamp<r->delay) return r->state;
    ++r->tries;
    if (f(ctx)) r->state=SUCCESS;
    else if (r->tries==4) r->state=FAILED;
    else { r->stamp=now; r->delay=1U<<r->tries; }
    return r->state;
}

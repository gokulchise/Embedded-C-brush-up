#include "module.h"
#include <string.h>

bool submit(Service *s)
{
    if(!s || s->state!=RUNNING || s->pending>=4) return false;
    ++s->pending; return true;
}
void shutdown_request(Service *s) { if(s && s->state==RUNNING) s->state=DRAINING; }
bool complete(Service *s) { if(!s || !s->pending || s->state==STOPPED) return false; --s->pending; return true; }
bool poll(Service *s,Release release,void *ctx)
{
    if(!s || !release || s->state!=DRAINING || s->pending) return false;
    s->state=STOPPED; release(ctx); return true;
}

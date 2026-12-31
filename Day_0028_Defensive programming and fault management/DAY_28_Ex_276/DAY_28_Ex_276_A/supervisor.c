#include "supervisor.h"
static bool launch(Supervisor *s,uint32_t now)
{
    if(!s->remaining || s->id==UINT64_MAX) { s->state=SUP_FAILED; return false; }
    --s->remaining; ++s->id; s->start=now; s->state=SUP_BUSY; return true;
}
bool Supervisor_Start(Supervisor *s,uint32_t now,uint32_t timeout,unsigned attempts)
{
    if(!s || s->state==SUP_BUSY || s->state==SUP_CANCELLING || !timeout || timeout>=UINT32_C(0x80000000) || !attempts || s->id==UINT64_MAX) return false;
    s->timeout=timeout; s->remaining=attempts; return launch(s,now);
}
void Supervisor_Poll(Supervisor *s,uint32_t now)
{ if(s && s->state==SUP_BUSY && now-s->start>=s->timeout) s->state=SUP_CANCELLING; }
bool Supervisor_CancelAck(Supervisor *s,uint64_t id,uint32_t now)
{ if(!s || s->state!=SUP_CANCELLING || id!=s->id) return false; (void)launch(s,now); return true; }
bool Supervisor_Complete(Supervisor *s,uint64_t id,bool ok,unsigned value)
{ if(!s || s->state!=SUP_BUSY || id!=s->id) return false; if(ok) { s->last_good=value; s->has_value=true; s->state=SUP_DONE; } else s->state=SUP_FAILED; return true; }

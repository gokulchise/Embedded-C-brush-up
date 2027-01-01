#include "module.h"
#include <string.h>
bool init(Service *s)
{
    s->r=(Reading)
    {
        .gain=1000
    };
    return mtx_init(&s->lock,mtx_plain)==thrd_success;
}
bool configure(Service *s,uint32_t expected,uint16_t gain)
{
    if(!gain||gain>1000||mtx_lock(&s->lock)!=thrd_success)return false;
    bool ok=s->r.revision==expected&&expected!=UINT32_MAX;
    if(ok)
    {
        s->r.gain=gain;
        ++s->r.revision;
        s->r.valid=false;
    }
    (void)mtx_unlock(&s->lock);
    return ok;
}
bool publish(Service *s,uint16_t raw)
{
    if(raw>4095||mtx_lock(&s->lock)!=thrd_success)return false;
    s->r.raw=raw;
    s->r.mv=(uint16_t)(((uint32_t)raw*s->r.gain+500U)/1000U);
    s->r.valid=true;
    (void)mtx_unlock(&s->lock);
    return true;
}
bool snapshot(Service *s,Reading *out)
{
    if(!out||mtx_lock(&s->lock)!=thrd_success)return false;
    *out=s->r;
    (void)mtx_unlock(&s->lock);
    return true;
}

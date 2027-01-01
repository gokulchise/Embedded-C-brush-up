#include "module.h"
#include <string.h>
bool init(Lease *l)
{
    l->gen=0;
    l->held=false;
    return mtx_init(&l->lock,mtx_plain)==thrd_success;
}
bool acquire(Lease *l,uint32_t *t)
{
    if(!t||mtx_lock(&l->lock)!=thrd_success)return false;
    bool ok=!l->held&&l->gen!=UINT32_MAX;
    if(ok)
    {
        l->held=true;
        *t=++l->gen;
    }
    (void)mtx_unlock(&l->lock);
    return ok;
}
bool release(Lease *l,uint32_t t)
{
    if(mtx_lock(&l->lock)!=thrd_success)return false;
    bool ok=l->held&&l->gen==t;
    if(ok)l->held=false;
    (void)mtx_unlock(&l->lock);
    return ok;
}

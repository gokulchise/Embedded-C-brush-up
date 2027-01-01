#include "module.h"
bool init(Lease *l)
{
    l->gen=0;
    l->held=false;
    return mtx_init(&l->m,mtx_plain)==thrd_success;
}
bool acquire(Lease *l,uint32_t *token)
{
    if(!token)return false;
    mtx_lock(&l->m);
    bool ok=!l->held&&l->gen!=UINT32_MAX;
    if(ok)
    {
        l->held=true;
        *token=++l->gen;
    }
    mtx_unlock(&l->m);
    return ok;
}
bool release(Lease *l,uint32_t token)
{
    mtx_lock(&l->m);
    bool ok=l->held&&token==l->gen;
    if(ok)l->held=false;
    mtx_unlock(&l->m);
    return ok;
}
void destroy(Lease *l)
{
    mtx_destroy(&l->m);
}

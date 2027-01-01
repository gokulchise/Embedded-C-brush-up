#include "module.h"
bool push(Ring *r,uint16_t v)
{
    unsigned h=atomic_load_explicit(&r->head,memory_order_relaxed);
    unsigned next=(h+1U)%CAP;
    if(next==atomic_load_explicit(&r->tail,memory_order_acquire))return false;
    r->a[h]=v;
    atomic_store_explicit(&r->head,next,memory_order_release);
    return true;
}
bool pop(Ring *r,uint16_t *out)
{
    unsigned t=atomic_load_explicit(&r->tail,memory_order_relaxed);
    if(!out||t==atomic_load_explicit(&r->head,memory_order_acquire))return false;
    *out=r->a[t];
    atomic_store_explicit(&r->tail,(t+1U)%CAP,memory_order_release);
    return true;
}

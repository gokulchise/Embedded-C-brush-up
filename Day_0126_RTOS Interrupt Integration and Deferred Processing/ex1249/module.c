#include "module.h"
#include <string.h>
void init(Ring *r)
{
    atomic_init(&r->head,0);
    atomic_init(&r->tail,0);
}
bool push(Ring *r,uint8_t v)
{
    unsigned h=atomic_load_explicit(&r->head,memory_order_relaxed);
    unsigned n=(h+1U)%8U;
    if(n==atomic_load_explicit(&r->tail,memory_order_acquire))return false;
    r->data[h]=v;
    atomic_store_explicit(&r->head,n,memory_order_release);
    return true;
}
bool pop(Ring *r,uint8_t *out)
{
    if(!out)return false;
    unsigned t=atomic_load_explicit(&r->tail,memory_order_relaxed);
    if(t==atomic_load_explicit(&r->head,memory_order_acquire))return false;
    *out=r->data[t];
    atomic_store_explicit(&r->tail,(t+1U)%8U,memory_order_release);
    return true;
}

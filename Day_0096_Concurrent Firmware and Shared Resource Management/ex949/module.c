#include "module.h"
bool send(Mail *m,uint32_t data)
{
    if(atomic_load_explicit(&m->full,memory_order_acquire))return false;
    m->data=data;
    atomic_store_explicit(&m->full,true,memory_order_release);
    return true;
}
bool receive(Mail *m,uint32_t *out)
{
    if(!out||!atomic_load_explicit(&m->full,memory_order_acquire))return false;
    *out=m->data;
    atomic_store_explicit(&m->full,false,memory_order_release);
    return true;
}

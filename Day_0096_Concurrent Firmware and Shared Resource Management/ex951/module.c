#include "module.h"
bool try_acquire(Lock *l)
{
    bool expected=false;
    return atomic_compare_exchange_strong_explicit(&l->held,&expected,true,memory_order_acquire,memory_order_relaxed);
}
void release(Lock *l)
{
    atomic_store_explicit(&l->held,false,memory_order_release);
}

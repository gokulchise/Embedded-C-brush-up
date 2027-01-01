#include "module.h"
#include <string.h>
void post(Events *e,unsigned mask)
{
    atomic_fetch_or_explicit(&e->flags,mask&15U,memory_order_relaxed);
}
unsigned take(Events *e)
{
    return atomic_exchange_explicit(&e->flags,0,memory_order_relaxed);
}

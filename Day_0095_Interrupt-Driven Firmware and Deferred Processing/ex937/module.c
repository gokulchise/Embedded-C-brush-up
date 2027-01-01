#include "module.h"
void raise_flags(Flags *f,unsigned bits)
{
    atomic_fetch_or_explicit(&f->bits,bits,memory_order_relaxed);
}
unsigned take(Flags *f)
{
    return atomic_exchange_explicit(&f->bits,0,memory_order_relaxed);
}

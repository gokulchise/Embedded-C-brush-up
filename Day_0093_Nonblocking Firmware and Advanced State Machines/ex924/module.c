#include "module.h"

bool change(Machine *m, unsigned next)
{
    if (next>=3 || !m->hook) return false;
    if (next==m->state) return true;
    m->hook(m->ctx,10U+m->state); m->hook(m->ctx,20U);
    m->state=next; m->hook(m->ctx,30U+next); return true;
}

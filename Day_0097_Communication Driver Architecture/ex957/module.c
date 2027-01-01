#include "module.h"
#include <string.h>
#include <limits.h>

Status tx_step(Tx *t, size_t budget, Write f, void *ctx)
{
    if (!t || !f || t->offset > t->n || (!t->data && t->n)) return ERROR;
    if (t->offset == t->n) return DONE;
    size_t rem = t->n - t->offset;
    size_t n = rem < budget ? rem : budget;
    if (!n) return PENDING;
    int k = f(ctx, t->data + t->offset, n);
    if (k < 0 || (size_t)k > n) return ERROR;
    t->offset += (size_t)k;
    return t->offset == t->n ? DONE : PENDING;
}

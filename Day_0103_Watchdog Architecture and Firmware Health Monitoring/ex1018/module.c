#include "module.h"
#include <string.h>

bool vote(Health *h, unsigned id)
{
    if (!h || id >= 4 || !(h->required & (1U << id))) return false;
    h->votes |= 1U << id;
    return true;
}
bool consume(Health *h)
{
    if (!h || !h->required || (h->required & ~15U) ||
        (h->votes & h->required) != h->required) return false;
    h->votes = 0;
    return true;
}

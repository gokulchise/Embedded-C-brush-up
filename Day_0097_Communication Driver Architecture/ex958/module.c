#include "module.h"
#include <string.h>
#include <limits.h>

Result feed(Line *s, uint8_t b, size_t *len)
{
    if (b == '\n') {
        if (s->dropping) { s->dropping=false; s->n=0; return DROPPED; }
        *len=s->n; s->n=0; return LINE;
    }
    if (!s->dropping) {
        if (s->n==CAP) s->dropping=true;
        else s->a[s->n++]=b;
    }
    return MORE;
}

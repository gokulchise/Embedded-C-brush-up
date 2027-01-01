#include "module.h"
#include <string.h>
#include <stdio.h>

Result feed(Parser *p, char ch)
{
    if (ch == '\r') return MORE;
    if (ch == '\n') {
        bool bad = p->drop;
        p->buf[p->n] = 0;
        p->n = 0;
        p->drop = false;
        return bad ? OVERFLOW : LINE;
    }
    if (p->drop) return MORE;
    if (p->n == sizeof p->buf - 1U) p->drop = true;
    else p->buf[p->n++] = ch;
    return MORE;
}

#include "module.h"
#include <string.h>
#include <stdio.h>

Result step(Tx *t, Write f, void *ctx)
{
    if(!t||!f||!t->data||t->used>t->n) return BAD;
    if(t->used==t->n) return DONE;
    size_t left=t->n-t->used;
    size_t offer=left<4?left:4;
    size_t sent=f(ctx,t->data+t->used,offer);
    if(sent>offer) return BAD;
    t->used+=sent;
    return t->used==t->n?DONE:PENDING;
}

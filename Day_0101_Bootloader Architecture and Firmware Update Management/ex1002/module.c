#include "module.h"
#include <string.h>

Result chunk(Stage *s,size_t offset,const uint8_t *a,size_t n)
{
    if(!s || !a || !n || offset>s->used || n>sizeof s->data-offset) return INVALID;
    if(offset<s->used) {
        return n<=s->used-offset && memcmp(s->data+offset,a,n)==0 ? REPLAY:INVALID;
    }
    memcpy(s->data+offset,a,n); s->used+=n; return NEW;
}

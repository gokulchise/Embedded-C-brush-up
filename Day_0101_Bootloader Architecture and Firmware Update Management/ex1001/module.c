#include "module.h"
#include <string.h>

bool begin(Image *i,size_t n)
{
    if (!i || !n || n>CAP) return false;
    *i=(Image){.length=n}; return true;
}
bool append(Image *i,size_t offset,const uint8_t *a,size_t n)
{
    if (!i || !a || !n || !i->length || offset!=i->used || n>i->length-i->used) return false;
    memcpy(i->data+i->used,a,n); i->used+=n; return true;
}

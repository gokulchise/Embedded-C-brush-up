#include "module.h"
#include <string.h>

bool slice(const uint8_t *src,size_t len,size_t pos,size_t n,uint8_t *dst,size_t cap)
{
    if (!src || !dst || pos > len || n > len-pos || n > cap)
        return false;
    memmove(dst,src+pos,n);
    return true;
}

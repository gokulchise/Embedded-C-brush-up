#include "module.h"
#include <string.h>

bool watermark(const uint8_t *stack,size_t n,size_t *unused)
{
    if(!stack || !n || !unused) return false;
    size_t i=0; while(i<n && stack[i]==0xA5) ++i;
    *unused=i; return true;
}

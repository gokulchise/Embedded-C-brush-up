#include "module.h"
#include <string.h>

uint32_t releases(uint32_t *phase,uint32_t now,uint32_t period)
{
    if(!phase || !period || period>INT32_MAX) return 0;
    uint32_t n=(now-*phase)/period; *phase+=n*period; return n;
}

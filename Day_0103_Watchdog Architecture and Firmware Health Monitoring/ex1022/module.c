#include "module.h"
#include <string.h>

void watchdog_reset(BootHealth *b)
{
    if(b->streak<UINT8_MAX) ++b->streak;
    b->degraded=b->streak>=3;
}
void healthy(BootHealth *b) { *b=(BootHealth){0}; }

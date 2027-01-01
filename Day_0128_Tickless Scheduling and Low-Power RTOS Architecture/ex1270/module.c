#include "module.h"
#include <string.h>
uint32_t cap(uint32_t deadline,uint32_t watchdog,uint32_t hardware,uint32_t guard)
{
    uint32_t v=deadline<watchdog?deadline:watchdog;
    if(hardware<v)v=hardware;
    return v>guard?v-guard:0;
}

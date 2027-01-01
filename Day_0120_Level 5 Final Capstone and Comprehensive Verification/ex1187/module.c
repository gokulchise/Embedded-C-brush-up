#include "module.h"
#include <string.h>

Config boot(bool stored,uint16_t low,uint16_t high)
{
    if(stored && low<high && high<=4095) return (Config){low,high,false};
    return (Config){1000,3000,true};
}

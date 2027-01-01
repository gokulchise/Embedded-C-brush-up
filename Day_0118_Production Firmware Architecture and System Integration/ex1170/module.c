#include "module.h"
#include <string.h>

bool update(Config *c,uint32_t expected,uint16_t low,uint16_t high)
{
    if(!c || expected!=c->rev || c->rev==UINT32_MAX || low>=high || high>4095) return false;
    *c=(Config){low,high,c->rev+1U}; return true;
}

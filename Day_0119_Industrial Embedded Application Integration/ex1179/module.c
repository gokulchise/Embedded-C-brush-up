#include "module.h"
#include <string.h>

bool apply(Config *c,Config next,bool stopped)
{
    if(!c || !stopped || next.low>=next.high || next.high>4095 || !next.period || next.period>1000) return false;
    *c=next; return true;
}

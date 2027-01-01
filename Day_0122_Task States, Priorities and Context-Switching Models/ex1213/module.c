#include "module.h"
#include <string.h>

bool exchange(Context *cpu,Context *old,const Context *next)
{
    if(!cpu || !old || !next || cpu==old || cpu==next || old==next) return false;
    Context saved=*cpu; *cpu=*next; *old=saved; return true;
}

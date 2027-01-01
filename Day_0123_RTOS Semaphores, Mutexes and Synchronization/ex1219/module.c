#include "module.h"
#include <string.h>
bool lock(Mutex *m,unsigned id)
{
    if(!m || id>=4 || m->owner) return false;
    m->owner=id+1;
    return true;
}
bool unlock(Mutex *m,unsigned id)
{
    if(!m || id>=4 || m->owner!=id+1) return false;
    m->owner=0;
    return true;
}

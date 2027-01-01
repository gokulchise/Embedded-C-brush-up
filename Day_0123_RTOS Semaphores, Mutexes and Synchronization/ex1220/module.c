#include "module.h"
#include <string.h>
bool lock(Mutex *m,unsigned id)
{
    if(!m || id>=4 || m->depth>=4 || (m->depth && m->owner!=id+1)) return false;
    m->owner=id+1;
    ++m->depth;
    return true;
}
bool unlock(Mutex *m,unsigned id)
{
    if(!m || id>=4 || !m->depth || m->owner!=id+1) return false;
    if(!--m->depth) m->owner=0;
    return true;
}

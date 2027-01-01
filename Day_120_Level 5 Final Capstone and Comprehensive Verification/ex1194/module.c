#include "module.h"
#include <string.h>

bool check(Monitor *m,Snapshot s)
{
    if(!m) return false;
    if((unsigned)s.mode>FAULT || s.duty>1000 || (s.duty && (s.mode!=RUNNING || !s.fresh || !s.known)) || (m->last==FAULT && s.mode==RUNNING)) m->violation=true;
    m->last=s.mode; return !m->violation;
}

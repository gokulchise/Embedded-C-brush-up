#include "module.h"
#include <string.h>

bool adjust(Usage *u,bool allocate,unsigned n)
{
    if(!u || u->live>128 || u->peak<u->live || u->peak>128) return false;
    if(allocate) { if(n>128-u->live) return false; u->live+=n; if(u->live>u->peak) u->peak=u->live; }
    else { if(n>u->live) return false; u->live-=n; }
    return true;
}

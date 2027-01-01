#include "module.h"
#include <string.h>

bool block(Task *t,uint32_t now,uint32_t duration)
{
    if(!t || t->state!=READY || !duration || duration>32) return false;
    *t=(Task){BLOCKED,now,duration}; return true;
}
bool wake(Task *t,uint32_t now)
{
    if(!t || t->state!=BLOCKED || now-t->stamp<t->duration) return false;
    t->state=READY; return true;
}

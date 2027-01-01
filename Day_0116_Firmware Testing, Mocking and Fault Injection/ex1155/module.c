#include "module.h"
#include <string.h>

bool request(Monitor *m,uint32_t now)
{
    if(m->state!=IDLE && m->state!=DONE) return false;
    *m=(Monitor){WAIT,now};
    return true;
}
State observe(Monitor *m,uint32_t now,bool completed)
{
    if(m->state==WAIT) {
        if(now-m->stamp>=5U) m->state=VIOLATION;
        else if(completed) m->state=DONE;
    }
    return m->state;
}

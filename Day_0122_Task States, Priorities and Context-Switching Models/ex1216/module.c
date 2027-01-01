#include "module.h"
#include <string.h>

bool delay(Kernel *k,unsigned id,uint32_t duration)
{
    if(!k || id>=3 || !duration || duration>4 || k->task[id].state!=READY) return false;
    Task *t=&k->task[id]; t->state=BLOCKED; t->stamp=k->now; t->duration=duration; return true;
}
bool suspend(Kernel *k,unsigned id)
{
    if(!k || id>=3 || k->task[id].state!=READY) return false;
    k->task[id].state=SUSPENDED; return true;
}
bool resume(Kernel *k,unsigned id)
{
    if(!k || id>=3 || k->task[id].state!=SUSPENDED) return false;
    k->task[id].state=READY; return true;
}
int tick(Kernel *k)
{
    if(!k) return -1;
    for(unsigned i=0;i<3;++i) {
        Task *t=&k->task[i];
        if(t->state==BLOCKED && k->now-t->stamp>=t->duration) t->state=READY;
    }
    int best=-1;
    for(unsigned j=0;j<3;++j) {
        unsigned i=(k->cursor+j)%3U;
        if(k->task[i].state==READY && (best<0 || i==0)) best=(int)i;
    }
    if(best>=0) {
        Task *t=&k->task[(unsigned)best];
        if(t->ran<UINT32_MAX) ++t->ran;
        if(best>0) k->cursor=((unsigned)best+1U)%3U;
    }
    ++k->now; return best;
}

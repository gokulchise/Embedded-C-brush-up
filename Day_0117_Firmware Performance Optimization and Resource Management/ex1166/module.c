#include "module.h"
#include <string.h>

bool submit(Scheduler *s,unsigned id,unsigned n)
{
    if(!s || id>=3 || n>8-s->pending[id]) return false;
    s->pending[id]+=n; return true;
}
unsigned dispatch(Scheduler *s,unsigned budget,Run run,void *ctx)
{
    if(!s || !run) return 0;
    unsigned used=0;
    while(used<budget) {
        unsigned k;
        for(k=0;k<3;++k) {
            unsigned i=(s->next+k)%3U;
            if(s->pending[i]) {
                --s->pending[i]; s->next=(i+1)%3U;
                run(ctx,i); ++used; break;
            }
        }
        if(k==3) break;
    }
    return used;
}

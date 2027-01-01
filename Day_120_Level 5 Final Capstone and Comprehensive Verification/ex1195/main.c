#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { bool ok; unsigned calls; } Mock;
static bool write(void *ctx,uint16_t v) { Mock *m=ctx; assert(v<=1000); ++m->calls; return m->ok; }

int main(void)
{
    for(unsigned mask=0;mask<16;++mask) {
        Output s={true,false,0}; Mock m={(mask&1)!=0,0}; bool ok=apply(&s,500,write,&m); assert(ok==m.ok&&s.known==ok&&s.locked==!ok);
        m.ok=(mask&2)!=0; unsigned calls=m.calls; bool next=apply(&s,800,write,&m); assert(next==(ok&&m.ok)); assert(m.calls==calls+(ok?1U:0U));
        m.ok=(mask&4)!=0; assert(reconcile(&s,write,&m)==m.ok); assert(s.known==m.ok&&s.locked==!m.ok); if(m.ok) assert(s.confirmed==0);
        m.ok=(mask&8)!=0; assert(apply(&s,100,write,&m)==((mask&4)!=0&&m.ok));
    } puts("16 integration failure histories: PASS");
    return 0;
}

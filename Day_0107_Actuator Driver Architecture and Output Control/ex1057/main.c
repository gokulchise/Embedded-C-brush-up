#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

typedef struct { bool level, fail; } Mock;
static bool wr(void *p, bool v) { Mock *m=p; if(m->fail)return false; m->level=v; return true; }
int main(void) {
    for(unsigned i=0;i<8;++i){Mock m={false,(i&4U)!=0}; Output o={(i&1U)!=0,false,wr,&m}; bool on=(i&2U)!=0;
        assert(set(&o,on)==!m.fail); assert(o.on==(!m.fail&&on)); if(!m.fail)assert(m.level==(on!=o.active_low));}
    puts("8 polarity/write outcomes: PASS");
}

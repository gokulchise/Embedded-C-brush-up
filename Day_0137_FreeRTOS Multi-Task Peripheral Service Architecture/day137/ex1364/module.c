#include "module.h"
#include "demo.h"

typedef struct {unsigned offset,total;bool fault;} Tx;
static bool update(Tx *s,unsigned written,bool certain)
{
    if(s->fault||s->offset==s->total)return false;
    if(!certain||written>s->total-s->offset){s->fault=true;return false;}
    s->offset+=written;return true;
}
void run_demo(void)
{
    unsigned n=0;for(unsigned t=1;t<=16;++t)for(unsigned o=0;o<=t;++o)for(unsigned w=0;w<=17;++w)for(unsigned c=0;c<2;++c){Tx s={o,t,false};bool ok=o<t&&c&&w<=t-o;CHECK(update(&s,w,c!=0)==ok);CHECK(s.offset==(ok?o+w:o));CHECK(s.fault==(o<t&&(!c||w>t-o)));++n;}printf("%u UART progress cases: PASS\n",n);
}

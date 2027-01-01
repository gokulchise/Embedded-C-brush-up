#include "module.h"
#include "demo.h"

typedef struct {uint32_t revision;uint16_t value;} Config;
typedef bool (*Apply)(void *,uint16_t);
static bool update(Config *c,uint32_t expected,uint16_t v,Apply f,void *ctx){if(c->revision!=expected||expected==UINT32_MAX||v>1000||!f(ctx,v))return false;c->value=v;++c->revision;return true;}
typedef struct {bool ok;unsigned calls;uint16_t v;} Mock;
static bool apply(void *ctx,uint16_t v){Mock *m=ctx;++m->calls;if(m->ok)m->v=v;return m->ok;}

void run_demo(void)
{
unsigned n=0;for(unsigned rev=0;rev<8;++rev)for(unsigned exp=0;exp<8;++exp)for(unsigned v=0;v<=1001;++v)for(unsigned ok=0;ok<2;++ok){Config c={rev,123};Mock m={ok!=0,0,123};bool call=rev==exp&&v<=1000;bool pass=call&&ok;CHECK(update(&c,exp,(uint16_t)v,apply,&m)==pass);CHECK(c.revision==rev+(unsigned)pass&&c.value==(pass?v:123)&&m.v==c.value&&m.calls==(unsigned)call);++n;}printf("%u configuration decisions: PASS\n",n);
}

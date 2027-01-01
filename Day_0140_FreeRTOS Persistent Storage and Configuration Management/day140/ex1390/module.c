#include "module.h"
#include "demo.h"

typedef struct {uint32_t rev;unsigned value;} Config;
static bool update(Config *c,uint32_t expected,unsigned value){if(c->rev!=expected||expected==UINT32_MAX||value>1000)return false;c->value=value;++c->rev;return true;}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<64;++a)for(unsigned b=0;b<64;++b)for(unsigned v=1000;v<=1001;++v){Config c={a,500};bool ok=a==b&&v==1000;CHECK(update(&c,b,v)==ok&&c.rev==a+(ok?1U:0U)&&c.value==(ok?v:500));++n;}Config c={UINT32_MAX,0};CHECK(!update(&c,UINT32_MAX,1));printf("%u revision decisions: PASS\n",n);}

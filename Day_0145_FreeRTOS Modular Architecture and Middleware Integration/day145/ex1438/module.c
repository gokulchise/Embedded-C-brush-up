#include "module.h"
#include "demo.h"

typedef struct {unsigned ready;unsigned dep[4];} Registry;
static bool start(Registry *r,unsigned id){if(id>=4||(r->ready&(1U<<id))||(r->dep[id]&~15U)||(r->dep[id]&~r->ready))return false;r->ready|=1U<<id;return true;}

void run_demo(void)
{
unsigned n=0;for(unsigned mask=0;mask<16;++mask)for(unsigned dep=0;dep<32;++dep)for(unsigned id=0;id<5;++id){Registry r={.ready=mask,.dep={dep,dep,dep,dep}};bool ok=id<4&&!(mask&(1U<<id))&&dep<16&&(dep&mask)==dep;CHECK(start(&r,id)==ok);CHECK(r.ready==(ok?mask|(1U<<id):mask));++n;}printf("%u registry decisions: PASS\n",n);
}

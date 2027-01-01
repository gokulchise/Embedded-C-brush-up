#include "module.h"
#include "demo.h"

typedef struct {uint32_t first,last;bool dirty;} Dirty;
static void change(Dirty *d,uint32_t now){if(!d->dirty)d->first=now;d->last=now;d->dirty=true;}
static bool due(const Dirty *d,uint32_t now){return d->dirty&&(now-d->last>=3||now-d->first>=10);}
static bool finish(Dirty *d,uint32_t now,bool success){if(!due(d,now)||!success)return false;d->dirty=false;return true;}
void run_demo(void){unsigned n=0;for(unsigned a=0;a<16;++a)for(unsigned b=0;b<=a;++b){Dirty d={0};uint32_t t=UINT32_MAX-5;change(&d,t);change(&d,t+b);bool ready=a-b>=3||a>=10;CHECK(due(&d,t+a)==ready);CHECK(!finish(&d,t+a,false)&&d.dirty);CHECK(finish(&d,t+a,true)==ready&&d.dirty==!ready);++n;}puts("136 dirty-write timing cases; failure retention: PASS");CHECK(n==136);}

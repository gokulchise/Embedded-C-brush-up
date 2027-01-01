#include "module.h"
#include "demo.h"

typedef bool (*Switch)(void *,bool);
typedef struct {unsigned refs;bool fault;} Lease;
static bool acquire(Lease *l,Switch f,void *ctx){
 if(l->fault||l->refs>=4)return false;
 if(!l->refs&&!f(ctx,true)){l->fault=true;return false;}
 ++l->refs;return true;
}
static bool release(Lease *l,Switch f,void *ctx){
 if(l->fault||!l->refs)return false;
 if(l->refs==1&&!f(ctx,false)){l->fault=true;return false;}
 --l->refs;return true;
}
typedef struct {bool ok,on;unsigned calls;} Mock;
static bool change(void *ctx,bool on){Mock *m=ctx;++m->calls;if(m->ok)m->on=on;return m->ok;}

void run_demo(void)
{
unsigned cases=0;for(unsigned n=0;n<=4;++n)for(unsigned op=0;op<2;++op)for(unsigned ok=0;ok<2;++ok)for(unsigned fault=0;fault<2;++fault){
 Lease l={n,fault!=0};Mock m={ok!=0,n!=0,0};bool edge=op?n==1:n==0;bool valid=!fault&&(op?n>0:n<4);bool expected=valid&&(!edge||ok);
 CHECK((op?release(&l,change,&m):acquire(&l,change,&m))==expected);CHECK(l.refs==(expected?(op?n-1:n+1):n));CHECK(m.calls==(valid&&edge?1U:0U));CHECK(l.fault==(fault||(valid&&edge&&!ok)));++cases;
}printf("%u power lease decisions: PASS\n",cases);
}

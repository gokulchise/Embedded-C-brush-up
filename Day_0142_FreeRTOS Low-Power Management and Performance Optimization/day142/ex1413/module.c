#include "module.h"
#include "demo.h"

typedef struct {unsigned desired,confirmed;bool valid;} Cache;
typedef bool (*Send)(void *,unsigned);
static bool flush(Cache *c,Send send,void *ctx){
 if(c->valid&&c->desired==c->confirmed)return true;
 if(!send(ctx,c->desired))return false;
 c->valid=true;c->confirmed=c->desired;return true;
}
typedef struct {unsigned calls,last;bool ok;} Mock;
static bool send(void *ctx,unsigned v){Mock *m=ctx;++m->calls;m->last=v;return m->ok;}

void run_demo(void)
{
unsigned cases=0;for(unsigned a=0;a<16;++a)for(unsigned b=0;b<16;++b)for(unsigned valid=0;valid<2;++valid)for(unsigned ok=0;ok<2;++ok){Cache c={a,b,valid!=0};Mock m={0,0,ok!=0};bool skip=valid&&a==b;CHECK(flush(&c,send,&m)==(skip||ok));CHECK(m.calls==(skip?0U:1U));CHECK(c.confirmed==(skip||ok?a:b));CHECK(c.valid==(valid||ok));++cases;}printf("%u cache publication cases: PASS\n",cases);
}

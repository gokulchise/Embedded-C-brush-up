#include "module.h"
#include "demo.h"

typedef bool (*Handler)(void *,uint16_t);
static bool route(const Handler h[3],void *ctx,unsigned op,uint16_t v){return op>=1&&op<=3&&h[op-1]&&h[op-1](ctx,v);}
typedef struct {unsigned calls,id;uint16_t v;} Mock;
static bool a(void *ctx,uint16_t v){Mock *m=ctx;++m->calls;m->id=1;m->v=v;return true;}
static bool b(void *ctx,uint16_t v){Mock *m=ctx;++m->calls;m->id=2;m->v=v;return false;}
static bool c(void *ctx,uint16_t v){Mock *m=ctx;++m->calls;m->id=3;m->v=v;return true;}

void run_demo(void)
{
unsigned n=0;for(unsigned mask=0;mask<8;++mask)for(unsigned op=0;op<8;++op)for(unsigned v=0;v<256;++v){Handler h[3]={mask&1?a:NULL,mask&2?b:NULL,mask&4?c:NULL};Mock m={0};bool called=op>=1&&op<=3&&(mask&(1U<<(op-1)));CHECK(route(h,&m,op,(uint16_t)v)==(called&&op!=2));CHECK(m.calls==(unsigned)called);if(called)CHECK(m.id==op&&m.v==v);++n;}printf("%u routing cases: PASS\n",n);
}

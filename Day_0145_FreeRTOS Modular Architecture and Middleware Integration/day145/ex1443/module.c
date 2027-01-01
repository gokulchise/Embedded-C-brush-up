#include "module.h"
#include "demo.h"

typedef struct {uint32_t gen;bool busy;} Request;
static bool begin(Request *r,uint32_t *id){if(r->busy||r->gen==UINT32_MAX)return false;r->busy=true;*id=++r->gen;return true;}
static bool finish(Request *r,uint32_t id){if(!r->busy||r->gen!=id)return false;r->busy=false;return true;}

void run_demo(void)
{
Request r={0};uint32_t t=0;for(unsigned i=0;i<10000;++i){CHECK(begin(&r,&t)&&t==i+1);CHECK(!begin(&r,&t));CHECK(!finish(&r,t-1));CHECK(finish(&r,t));CHECK(!finish(&r,t));}r.gen=UINT32_MAX;CHECK(!begin(&r,&t));puts("10000 request lifecycles: PASS");
}

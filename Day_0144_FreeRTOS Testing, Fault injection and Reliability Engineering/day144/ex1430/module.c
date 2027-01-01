#include "module.h"
#include "demo.h"

typedef enum {OK,TRANSIENT,PERMANENT,UNCERTAIN} Result;
typedef Result (*Action)(void *);
static Result run(Action action,void *ctx){for(unsigned i=0;i<3;++i){Result r=action(ctx);if(r!=TRANSIENT)return r;}return TRANSIENT;}
typedef struct {Result seq[3];unsigned calls;} Mock;
static Result attempt(void *ctx){Mock *m=ctx;CHECK(m->calls<3);return m->seq[m->calls++];}

void run_demo(void)
{
unsigned cases=0;for(unsigned a=0;a<4;++a)for(unsigned b=0;b<4;++b)for(unsigned c=0;c<4;++c){Mock m={{(Result)a,(Result)b,(Result)c},0};unsigned i=0;while(i<2&&m.seq[i]==TRANSIENT)++i;CHECK(run(attempt,&m)==m.seq[i]&&m.calls==i+1);++cases;}printf("%u retry scripts: PASS\n",cases);
}

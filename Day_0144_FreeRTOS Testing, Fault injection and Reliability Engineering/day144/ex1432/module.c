#include "module.h"
#include "demo.h"

typedef enum {READY,FAILED,UNCERTAIN} Result;
typedef bool (*Action)(void *,unsigned);
static Result start(Action open,Action close,void *ctx){for(unsigned i=0;i<4;++i){if(!open(ctx,i)){bool clean=true;while(i){--i;if(!close(ctx,i))clean=false;}return clean?FAILED:UNCERTAIN;}}return READY;}
typedef struct {unsigned fail,cleanup,opened,closed,held;} Mock;
static bool open_mock(void *ctx,unsigned i){Mock *m=ctx;CHECK(i==m->opened++);if(i==m->fail)return false;++m->held;return true;}
static bool close_mock(void *ctx,unsigned i){Mock *m=ctx;CHECK(m->held&&i==--m->held);++m->closed;return !(m->cleanup&(1U<<i));}

void run_demo(void)
{
unsigned n=0;for(unsigned fail=0;fail<=4;++fail)for(unsigned mask=0;mask<16;++mask){Mock m={fail,mask,0,0,0};Result expected=fail==4?READY:(mask&((1U<<fail)-1))?UNCERTAIN:FAILED;CHECK(start(open_mock,close_mock,&m)==expected);CHECK(m.opened==(fail==4?4U:fail+1)&&m.closed==(fail==4?0U:fail));++n;}printf("%u startup rollback outcomes: PASS\n",n);
}

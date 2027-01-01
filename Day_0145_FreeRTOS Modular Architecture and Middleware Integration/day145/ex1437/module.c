#include "module.h"
#include "demo.h"

typedef bool (*Read)(void *,uint16_t *);
typedef struct {unsigned major,minor,caps;Read read;void *ctx;} Port;
static bool bind(const Port *p,unsigned minor,unsigned need){return p&&p->major==1&&p->minor>=minor&&(p->caps&need)==need&&p->read;}
static bool mock(void *ctx,uint16_t *v){(void)ctx;*v=42;return true;}

void run_demo(void)
{
unsigned n=0;for(unsigned a=0;a<3;++a)for(unsigned b=0;b<4;++b)for(unsigned c=0;c<16;++c)for(unsigned m=0;m<4;++m)for(unsigned r=0;r<16;++r){Port p={a,b,c,mock,NULL};CHECK(bind(&p,m,r)==(a==1&&b>=m&&(c&r)==r));++n;}Port p={1,1,15,NULL,NULL};CHECK(!bind(&p,1,1));printf("%u interface admission cases: PASS\n",n);
}

#include "module.h"
#include "demo.h"

typedef struct {unsigned low,high,period,flags;} Config;
static bool valid(Config c){return c.low<c.high&&c.high<=4095&&c.period>=1&&c.period<=1000&&!(c.flags&~3U);}
void run_demo(void){unsigned n=0;const unsigned v[]={0,1,100,4095,4096};const unsigned p[]={0,1,1000,1001};for(unsigned a=0;a<5;++a)for(unsigned b=0;b<5;++b)for(unsigned t=0;t<4;++t)for(unsigned f=0;f<8;++f){CHECK(valid((Config){v[a],v[b],p[t],f})==(a<b&&b<4&&t>0&&t<3&&f<4));++n;}printf("%u config decisions: PASS\n",n);}

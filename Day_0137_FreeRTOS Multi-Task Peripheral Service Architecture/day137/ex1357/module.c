#include "module.h"
#include "demo.h"

typedef struct {unsigned id,addr,op,len;} Request;
static bool valid(Request r)
{
    return r.id!=0 && r.addr>=8 && r.addr<=119 && r.op<2 && r.len>=1 && r.len<=8;
}
void run_demo(void)
{
    unsigned n=0;
    for(unsigned a=0;a<128;++a)for(unsigned op=0;op<4;++op)for(unsigned len=0;len<12;++len)for(unsigned id=0;id<2;++id){
        CHECK(valid((Request){id,a,op,len})==(id!=0 && a>=8 && a<=119 && op<2 && len>=1 && len<=8));++n;
    }
    printf("%u request validations: PASS\n",n);
}

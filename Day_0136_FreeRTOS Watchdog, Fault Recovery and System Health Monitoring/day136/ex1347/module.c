#include "module.h"
#include "demo.h"

typedef struct{uint32_t stamp[3];unsigned seen;} Beats;
static unsigned stale(const Beats *b,uint32_t now,uint32_t limit)
{
    unsigned bad=0;
    for(unsigned i=0;i<3;++i)if(!(b->seen&(1U<<i))||now-b->stamp[i]>=limit)bad|=1U<<i;
    return bad;
}
void run_demo(void)
{
    unsigned n=0;uint32_t now=3;
    for(unsigned m=0;m<8;++m)for(uint32_t a=0;a<16;++a)for(uint32_t b=0;b<16;++b)for(uint32_t c=0;c<16;++c){Beats x={{now-a,now-b,now-c},m};unsigned ref=(~m)&7U;if(a>=8)ref|=1;if(b>=8)ref|=2;if(c>=8)ref|=4;CHECK(stale(&x,now,8)==ref);++n;}
    printf("%u heartbeat freshness cases: PASS\n",n);
}

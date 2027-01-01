#include "module.h"
#include "demo.h"

static int choose(const unsigned p[4],unsigned mask)
{
    if(mask&~15U)return -1;
    int best=-1;for(unsigned i=0;i<4;++i){if(p[i]>3)return -1;if((mask&(1U<<i))&&(best<0||p[i]<p[(unsigned)best]))best=(int)i;}return best;
}
void run_demo(void)
{
    unsigned n=0;for(unsigned v=0;v<256;++v)for(unsigned m=0;m<16;++m){unsigned p[4];for(unsigned i=0;i<4;++i)p[i]=(v>>(2*i))&3U;int ref=-1;for(unsigned k=0;k<4&&ref<0;++k)for(unsigned i=0;i<4;++i)if((m&(1U<<i))&&p[i]==k){ref=(int)i;break;}CHECK(choose(p,m)==ref);++n;}printf("%u priority decisions: PASS\n",n);
}

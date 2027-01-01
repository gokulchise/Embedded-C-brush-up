#include "module.h"
#include "demo.h"

static bool retry(bool read,bool no_effect,bool transient,unsigned attempts){return transient&&attempts>0&&attempts<3&&(read||no_effect);}
void run_demo(void)
{
    unsigned n=0;for(unsigned a=0;a<8;++a)for(unsigned f=0;f<8;++f){bool r=(f&1U)!=0,e=(f&2U)!=0,t=(f&4U)!=0;CHECK(retry(r,e,t,a)==(t&&a>=1&&a<=2&&(r||e)));++n;}printf("%u retry decisions: PASS\n",n);
}

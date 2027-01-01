#include "module.h"
#include "demo.h"

typedef struct{unsigned streak;bool degraded;} Boot;
static void boot(Boot *b){if(b->streak<3)++b->streak;b->degraded=b->streak==3;}
static void healthy(Boot *b){*b=(Boot){0};}
void run_demo(void)
{
    unsigned n=0;for(unsigned h=0;h<4096;++h){Boot b={0};unsigned count=0;for(unsigned i=0;i<12;++i){if(h&(1U<<i)){healthy(&b);count=0;}else{boot(&b);if(count<3)++count;}CHECK(b.streak==count&&b.degraded==(count==3));++n;}}
    printf("%u boot health states: PASS\n",n);
}

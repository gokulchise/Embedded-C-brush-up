#include "module.h"
#include "demo.h"

typedef enum {INVALID,CRITICAL,WARN,NORMAL} Margin;
static Margin classify(unsigned total,unsigned unused)
{
    if(!total||unused>total)return INVALID;
    if(!unused)return CRITICAL;
    return unused<32?WARN:NORMAL;
}
void run_demo(void)
{
    unsigned checks=0;
    for(unsigned t=0;t<128;++t)for(unsigned u=0;u<128;++u){
        Margin ref=!t||u>t?INVALID:u>=32?NORMAL:u?WARN:CRITICAL;
        CHECK(classify(t,u)==ref);++checks;
    }
    printf("%u stack margin decisions: PASS\n",checks);
}

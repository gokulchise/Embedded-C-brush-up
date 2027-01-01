#include "module.h"
#include "demo.h"

typedef enum{EARLY,PERMITTED,EXPIRED} Decision;
static Decision window(uint32_t now,uint32_t last){uint32_t d=now-last;return d<3?EARLY:d<10?PERMITTED:EXPIRED;}
void run_demo(void)
{
    unsigned n=0;for(uint32_t s=0;s<256;++s)for(uint32_t d=0;d<64;++d){uint32_t last=UINT32_MAX-s;Decision ref=d>=10?EXPIRED:d>=3?PERMITTED:EARLY;CHECK(window(last+d,last)==ref);++n;}
    printf("%u watchdog window cases: PASS\n",n);
}

#include "module.h"
#include "demo.h"

typedef struct {uint32_t stamp,lost;bool seen;} Gate;
static bool admit(Gate *g,uint32_t now){if(g->seen&&now-g->stamp<5){if(g->lost<UINT32_MAX)++g->lost;return false;}g->seen=true;g->stamp=now;return true;}

void run_demo(void)
{
unsigned checks=0;for(unsigned h=0;h<4096;++h){Gate g={0};int last=-100;unsigned lost=0;for(unsigned i=0;i<12;++i)if(h&(1U<<i)){bool ok=(int)i-last>=5;CHECK(admit(&g,UINT32_MAX-4+i)==ok);if(ok)last=(int)i;else ++lost;CHECK(g.lost==lost);++checks;}}printf("%u event rate decisions: PASS\n",checks);
}

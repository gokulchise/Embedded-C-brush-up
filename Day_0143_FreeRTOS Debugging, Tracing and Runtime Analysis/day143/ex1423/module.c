#include "module.h"
#include "demo.h"

typedef struct {uint32_t last,lost;bool seen;} Seq;
static bool accept(Seq *s,uint32_t v){if(!s->seen){s->seen=true;s->last=v;return true;}uint32_t d=v-s->last;if(!d||d>INT32_MAX)return false;uint32_t gap=d-1;s->lost=gap>UINT32_MAX-s->lost?UINT32_MAX:s->lost+gap;s->last=v;return true;}

void run_demo(void)
{
unsigned n=0;for(unsigned i=0;i<256;++i)for(unsigned j=0;j<256;++j){Seq s={UINT32_MAX-i,5,true};uint32_t d=(uint32_t)((int)j-128);bool ok=j>128;CHECK(accept(&s,s.last+d)==ok);CHECK(s.lost==(ok?5+j-129:5));++n;}Seq s={0};CHECK(accept(&s,123));CHECK(!accept(&s,123+UINT32_C(0x80000000)));printf("%u sequence comparisons: PASS\n",n);
}

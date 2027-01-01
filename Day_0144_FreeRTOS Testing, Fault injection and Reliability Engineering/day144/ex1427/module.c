#include "module.h"
#include "demo.h"

typedef struct {unsigned mask,next;} Mock;
static bool transfer(Mock *m){if(m->next>=8)return false;unsigned i=m->next++;return !(m->mask&(1U<<i));}

void run_demo(void)
{
unsigned checks=0;for(unsigned mask=0;mask<256;++mask){Mock m={mask,0};for(unsigned i=0;i<8;++i){CHECK(transfer(&m)==(!(mask&(1U<<i))));CHECK(m.next==i+1);++checks;}CHECK(!transfer(&m)&&m.next==8);}printf("%u scripted fault outcomes: PASS\n",checks);
}

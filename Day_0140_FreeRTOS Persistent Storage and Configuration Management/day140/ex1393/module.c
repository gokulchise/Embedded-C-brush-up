#include "module.h"
#include "demo.h"

static bool valid(const uint8_t b[4]){return b[0]==1&&((unsigned)b[1]+b[2])==255&&b[3]==0;}
void run_demo(void){unsigned n=0;for(unsigned v=0;v<256;++v)for(unsigned m=0;m<256;++m){uint8_t b[4]={1,(uint8_t)v,(uint8_t)(255-v),(uint8_t)m};CHECK(valid(b)==(m==0));b[2]^=1;CHECK(!valid(b));++n;}printf("%u marker cases plus complement corruption: PASS\n",n);}

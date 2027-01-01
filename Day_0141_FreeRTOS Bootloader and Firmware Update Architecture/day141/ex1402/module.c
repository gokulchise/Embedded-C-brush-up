#include "module.h"
#include "demo.h"

static bool admit(uint32_t version,uint32_t floor,bool authenticated,bool target,bool complete){
 return authenticated&&target&&complete&&version>floor;
}

void run_demo(void)
{
unsigned cases=0;for(unsigned v=0;v<64;++v)for(unsigned f=0;f<64;++f)for(unsigned flags=0;flags<8;++flags){
 CHECK(admit(v,f,(flags&1)!=0,(flags&2)!=0,(flags&4)!=0)==(v>f&&flags==7));++cases;}
CHECK(!admit(UINT32_MAX,UINT32_MAX,true,true,true));printf("%u admission policies: PASS\n",cases);
}

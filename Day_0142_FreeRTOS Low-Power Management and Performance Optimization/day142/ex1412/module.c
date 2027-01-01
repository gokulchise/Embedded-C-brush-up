#include "module.h"
#include "demo.h"

static bool load(uint32_t busy,uint32_t idle,uint32_t sleep,unsigned *out){
 uint64_t total=(uint64_t)busy+idle+sleep;if(!total||!out)return false;
 *out=(unsigned)(((uint64_t)busy*1000+total/2)/total);return true;
}

void run_demo(void)
{
unsigned cases=0;for(unsigned b=0;b<32;++b)for(unsigned i=0;i<32;++i)for(unsigned s=0;s<32;++s){unsigned out=9999,total=b+i+s;CHECK(load(b,i,s,&out)==(total!=0));if(total)CHECK(out==(b*1000+total/2)/total);else CHECK(out==9999);++cases;}unsigned v;CHECK(load(UINT32_MAX,UINT32_MAX,UINT32_MAX,&v)&&v==333);printf("%u residency calculations: PASS\n",cases);
}

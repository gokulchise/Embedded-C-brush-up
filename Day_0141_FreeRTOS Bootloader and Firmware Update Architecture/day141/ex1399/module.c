#include "module.h"
#include "demo.h"

static bool chunk(uint32_t total,uint32_t *next,uint32_t offset,uint32_t len){
 if(!next||*next>total||offset!=*next||!len||len>16||len>total-*next)return false;
 *next+=len;return true;
}

void run_demo(void)
{
unsigned cases=0;
for(unsigned n=0;n<32;++n)for(unsigned off=0;off<32;++off)for(unsigned len=0;len<32;++len){
 uint32_t p=n;bool ok=off==n&&len&&len<=16&&n+len<=24;
 CHECK(chunk(24,&p,off,len)==ok);CHECK(p==(ok?n+len:n));++cases;
}
printf("%u chunk decisions: PASS\n",cases);
}

#include "module.h"
#include "demo.h"

typedef struct {uint32_t version,size;} Manifest;
static uint32_t be(const uint8_t *b){uint32_t v=0;for(unsigned i=0;i<4;++i)v=(v<<8)|b[i];return v;}
static bool decode(const uint8_t *b,size_t n,Manifest *m){
 if(!b||!m||n!=9||b[0]!=1)return false;
 Manifest v={be(b+1),be(b+5)};
 if(!v.version||!v.size||v.size>4096)return false;
 *m=v;return true;
}

void run_demo(void)
{
unsigned cases=0;
for(unsigned v=0;v<16;++v)for(unsigned s=0;s<256;++s)for(unsigned fmt=0;fmt<2;++fmt){
 uint8_t b[9]={(uint8_t)fmt,0,0,0,(uint8_t)v,0,0,0,(uint8_t)s};Manifest m={77,88};
 bool ok=fmt==1&&v&&s;CHECK(decode(b,9,&m)==ok);
 CHECK(m.version==(ok?v:77U)&&m.size==(ok?s:88U));++cases;
}
uint8_t bad[9]={1,0,0,0,1,0,0,0x10,1};Manifest m={0};CHECK(!decode(bad,9,&m));CHECK(!decode(bad,8,&m));
printf("%u manifest cases: PASS\n",cases);
}

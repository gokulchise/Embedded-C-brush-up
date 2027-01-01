#include "module.h"
#include "demo.h"

static void encode(uint8_t cause,uint16_t boot,uint8_t a[5])
{a[0]=1;a[1]=cause;a[2]=(uint8_t)(boot>>8);a[3]=(uint8_t)boot;a[4]=(uint8_t)(a[0]^a[1]^a[2]^a[3]);}
static bool decode(const uint8_t a[5],uint8_t *cause,uint16_t *boot)
{if(a[0]!=1||(a[0]^a[1]^a[2]^a[3]^a[4]))return false;*cause=a[1];*boot=(uint16_t)(((unsigned)a[2]<<8)|a[3]);return true;}
void run_demo(void)
{
    unsigned n=0;for(unsigned i=0;i<256;++i){uint8_t a[5],c=0;uint16_t b=0;encode((uint8_t)i,(uint16_t)(i*257U),a);CHECK(decode(a,&c,&b)&&c==i&&b==i*257U);for(unsigned j=0;j<40;++j){a[j/8]^=(uint8_t)(1U<<(j%8));CHECK(!decode(a,&c,&b));a[j/8]^=(uint8_t)(1U<<(j%8));++n;}}
    printf("256 records; %u single-bit corruptions rejected: PASS\n",n);
}

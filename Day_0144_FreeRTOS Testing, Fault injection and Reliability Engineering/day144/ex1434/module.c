#include "module.h"
#include "demo.h"

static uint8_t crc(const uint8_t *b,unsigned n){uint8_t c=0;for(unsigned i=0;i<n;++i){c^=b[i];for(unsigned j=0;j<8;++j)c=(uint8_t)(((unsigned)c<<1)^((c&128U)?7U:0U));}return c;}
static void encode(uint16_t code,uint16_t seq,uint8_t b[5]){b[0]=(uint8_t)(code>>8);b[1]=(uint8_t)code;b[2]=(uint8_t)(seq>>8);b[3]=(uint8_t)seq;b[4]=crc(b,4);}
static bool valid(const uint8_t b[5]){return crc(b,4)==b[4];}

void run_demo(void)
{
unsigned n=0;CHECK(crc((const uint8_t *)"123456789",9)==0xF4);for(unsigned i=0;i<256;++i){uint8_t b[5];encode((uint16_t)(i*257),(uint16_t)(i*101),b);CHECK(valid(b));for(unsigned j=0;j<40;++j){b[j/8]^=(uint8_t)(1U<<(j%8));CHECK(!valid(b));b[j/8]^=(uint8_t)(1U<<(j%8));++n;}CHECK(valid(b));}printf("%u single-bit corruptions: PASS\n",n);
}

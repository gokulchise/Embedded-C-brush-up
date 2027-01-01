#include "module.h"
#include "demo.h"

static uint16_t crc(const uint8_t *p,unsigned n){uint32_t c=0xffff;for(unsigned i=0;i<n;++i){c^=(uint32_t)p[i]<<8;for(unsigned k=0;k<8;++k)c=((c<<1)^((c&0x8000)?0x1021U:0))&0xffff;}return (uint16_t)c;}
void run_demo(void){CHECK(crc((const uint8_t *)"123456789",9)==0x29b1);unsigned n=0;for(unsigned v=0;v<256;++v){uint8_t a[6]={(uint8_t)v,2,3,4,5,6};uint16_t c=crc(a,6);for(unsigned j=0;j<48;++j){a[j/8]^=(uint8_t)(1U<<(j%8));CHECK(crc(a,6)!=c);a[j/8]^=(uint8_t)(1U<<(j%8));++n;}}printf("%u single-bit corruptions: PASS\n",n);}

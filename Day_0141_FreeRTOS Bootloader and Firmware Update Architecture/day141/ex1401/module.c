#include "module.h"
#include "demo.h"

static uint32_t update(uint32_t crc,const uint8_t *b,size_t n){
 for(size_t i=0;i<n;++i){crc^=b[i];for(unsigned j=0;j<8;++j)crc=(crc>>1)^((crc&1U)?UINT32_C(0xEDB88320):0);}
 return crc;
}

void run_demo(void)
{
const uint8_t v[]="123456789";CHECK((update(UINT32_MAX,v,9)^UINT32_MAX)==UINT32_C(0xCBF43926));
uint8_t b[64];unsigned cases=0;
for(unsigned seed=0;seed<64;++seed){for(unsigned i=0;i<64;++i)b[i]=(uint8_t)(i*31U+seed);
 uint32_t full=update(UINT32_MAX,b,64);for(unsigned split=0;split<=64;++split){CHECK(update(update(UINT32_MAX,b,split),b+split,64-split)==full);++cases;}}
printf("%u CRC split checks; known vector: PASS\n",cases);
}

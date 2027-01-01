#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    assert(crc16((const uint8_t *)"123456789",9)==0x29B1U);
    uint8_t b[4]; uint16_t v;
    for (unsigned i=0;i<256;++i) {
        encode((uint16_t)(i*257U),b); assert(decode(b,&v) && v==i*257U);
        for (unsigned k=0;k<32;++k) { b[k/8]^=(uint8_t)(1U<<(k%8)); v=123; assert(!decode(b,&v)&&v==123); b[k/8]^=(uint8_t)(1U<<(k%8)); }
    }
    puts("CRC=0x29B1; 8192 single-bit corruptions rejected: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    assert(crc16(0xffff,(const uint8_t*)"123456789",9)==0x29b1);
    uint8_t a[32];for(unsigned i=0;i<32;++i)a[i]=(uint8_t)(i*7U);
    unsigned cases=0;for(size_t n=0;n<=32;++n)for(size_t k=0;k<=n;++k){assert(crc16(crc16(0xffff,a,k),a+k,n-k)==crc16(0xffff,a,n));++cases;}
    printf("%u CRC split checks; known vector: PASS\n",cases);
    return 0;
}

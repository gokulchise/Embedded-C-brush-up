#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    for(unsigned v=0;v<256;++v){uint8_t a[8];for(unsigned j=0;j<8;++j)a[j]=(uint8_t)(v+j);uint16_t c=crc16(0xffff,a,8);assert(check(a,8,c));for(unsigned b=0;b<64;++b){uint8_t m=(uint8_t)(1U<<(b%8));a[b/8]^=m;assert(!check(a,8,c));a[b/8]^=m;}}
    puts("16384 single-bit corruptions rejected: PASS");
    return 0;
}

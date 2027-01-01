#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

int main(void){const uint8_t a[]="123456789";assert(crc_update(0xFFFF,a,9)==0x29B1);unsigned cases=0;for(unsigned x=0;x<256;++x){uint8_t b[8];for(unsigned i=0;i<8;++i)b[i]=(uint8_t)(x+17*i);uint16_t full=crc_update(0xFFFF,b,8);for(size_t k=0;k<=8;++k){assert(crc_update(crc_update(0xFFFF,b,k),b+k,8-k)==full);++cases;}}printf("CRC=0x29B1; %u split checks: PASS\n",cases);}

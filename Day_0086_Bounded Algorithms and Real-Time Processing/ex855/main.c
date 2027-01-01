#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

/* Incremental CRC-16 processing */
typedef struct { uint16_t crc;size_t pos; } Crc;
static uint16_t byte_crc(uint16_t crc,uint8_t x){
    crc=(uint16_t)(crc^((uint16_t)x<<8));
    for(unsigned i=0;i<8;i++){uint32_t v=(uint32_t)crc<<1;if(crc&0x8000U)v^=0x1021U;crc=(uint16_t)v;}
    return crc;
}
static size_t step(Crc *s,const uint8_t *a,size_t n,size_t budget){
    size_t k=0;while(s->pos<n&&k<budget){s->crc=byte_crc(s->crc,a[s->pos++]);++k;}return k;
}

int main(void)
{
const uint8_t a[]="123456789";
for(size_t b=1;b<=9;b++){Crc s={0xFFFF,0};while(s.pos<9)assert(step(&s,a,9,b)<=b);assert(s.crc==0x29B1);}
puts("CRC-16/CCITT-FALSE=0x29B1; 9 budgets: PASS");
return 0;
}

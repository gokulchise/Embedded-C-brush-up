#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
static Record recover(const uint8_t *p,size_t n)
{
    Record safe={0,100U,0U},r;
    if(decode(p,n,&r))return r;
    if(n!=REC_SIZE||p[0]!=0xC7U||p[1]!=0U||p[11]!=COMMITTED||crc16(p,9)!=((uint32_t)p[9]<<8U|p[10]))return safe;
    uint32_t seconds=(uint32_t)p[6]<<8U|p[7];
    if(seconds==0U||seconds>10U||p[8]>1U)return safe;
    r=(Record){0,(uint16_t)(seconds*1000U),p[8]};
    for(unsigned i=0;i<4U;i++)r.generation=(r.generation<<8U)|p[2U+i];
    return r;
}
int main(void)
{
    uint8_t p[REC_SIZE]; Record r={7U,100U,1U}; assert(encode(r,p));
    p[1]=0; p[6]=0;p[7]=2;uint16_t crc=crc16(p,9);p[9]=(uint8_t)(crc>>8U);p[10]=(uint8_t)crc;
    r=recover(p,sizeof p);assert(r.interval==2000U&&r.generation==7U&&r.enabled==1U);
    printf("Legacy 2 seconds -> %u ms\n",(unsigned)r.interval);
    p[3]^=1U;r=recover(p,sizeof p);assert(r.interval==100U&&r.enabled==0U);
    puts("CRC failure -> disabled defaults: PASS");
}

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "record.h"
int main(void)
{
    uint8_t p[REC_SIZE]; Record r={42U,200U,1U},out={0};
    assert(crc16((const uint8_t *)"123456789",9U)==0x29B1U);
    assert(encode(r,p)&&decode(p,sizeof p,&out));
    assert(out.generation==42U && out.interval==200U && out.enabled==1U);
    for(size_t i=0;i<REC_SIZE;i++)for(unsigned b=0;b<8U;b++){
        p[i]^=(uint8_t)(1U<<b); assert(!decode(p,sizeof p,&out));
        assert(out.generation==42U); p[i]^=(uint8_t)(1U<<b);
    }
    assert(!decode(p,REC_SIZE-1U,&out));
    for(size_t i=0;i<REC_SIZE;i++)printf("%02X ",(unsigned)p[i]);
    puts("\n96 single-bit corruptions rejected: PASS");
}

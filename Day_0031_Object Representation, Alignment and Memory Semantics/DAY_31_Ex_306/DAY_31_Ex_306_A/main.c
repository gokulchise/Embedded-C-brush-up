#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "diagnostic.h"

int main(void) {
    uint8_t frame[]={1,2,0,0,0,100,0xFE,0x93,3,0xAA,0xBB,0xCC};
    Diagnostic r={0}; assert(Diagnostic_Decode(frame,sizeof frame,&r));
    assert(r.id==2&&r.tick==100&&r.reading==-365&&r.payload_len==3&&r.payload==frame+9);
    printf("ID=%u tick=%" PRIu32 " reading=%" PRId32 " payload=",(unsigned)r.id,r.tick,r.reading);
    for(size_t i=0;i<r.payload_len;++i) printf("%02X%s",(unsigned)r.payload[i],i+1==r.payload_len?"\n":" ");
    Diagnostic saved=r;
    for(size_t n=0;n<sizeof frame;++n) {
        assert(!Diagnostic_Decode(frame,n,&r));
        assert(r.id==saved.id&&r.tick==saved.tick&&r.reading==saved.reading&&r.payload_len==saved.payload_len&&r.payload==saved.payload);
    }
    frame[0]=2; assert(!Diagnostic_Decode(frame,sizeof frame,&r)); frame[0]=1;
    frame[8]=4; assert(!Diagnostic_Decode(frame,sizeof frame,&r)); frame[8]=3;
    assert(!Diagnostic_Decode(NULL,sizeof frame,&r)); assert(!Diagnostic_Decode(frame,sizeof frame,NULL));
    assert(r.payload==saved.payload&&r.reading==saved.reading);
    puts("Bounded decoding and output preservation: PASS");
}

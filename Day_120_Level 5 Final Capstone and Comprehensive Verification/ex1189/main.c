#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>


int main(void)
{
    for(unsigned op=0;op<256;++op) for(unsigned arg=0;arg<256;++arg) {
        uint8_t a[4]={1,(uint8_t)op,(uint8_t)arg,(uint8_t)(1U^op^arg)}; Command out={99,99};
        bool ok=(op==1&&arg<=100)||((op==2||op==3)&&arg==0);
        assert(decode(a,4,&out)==ok); assert(out.op==(ok?op:99)&&out.arg==(ok?arg:99));
        a[3]^=1; assert(!decode(a,4,&out));
    } puts("65536 command pairs plus checksum rejection: PASS");
    return 0;
}

#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    uint8_t a[SLOT],b[SLOT]; Record r;
    for (uint32_t g=0;g<65536;++g) {
        encode((Record){(uint16_t)g,10},a); encode((Record){(uint16_t)(g+1U),20},b);
        assert(select_slot(a,b,&r)==1 && r.value==20);
        b[6]=255; assert(select_slot(a,b,&r)==0 && r.value==10);
    }
    encode((Record){0,1},a); encode((Record){32768,2},b); assert(select_slot(a,b,&r)==-2);
    encode((Record){0,2},b); assert(select_slot(a,b,&r)==-2);
    memset(a,255,SLOT); memset(b,255,SLOT); assert(select_slot(a,b,&r)==-1);
    puts("65536 generation transitions; invalid/ambiguous/conflicting slots: PASS");
    return 0;
}

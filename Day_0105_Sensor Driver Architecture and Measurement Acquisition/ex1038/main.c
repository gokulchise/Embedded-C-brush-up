#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main(void) {
    for (uint32_t i=0;i<65536;++i) {
        uint8_t a[2]={(uint8_t)(i>>8),(uint8_t)i}; int32_t v;
        assert(decode(a,2,&v)); assert(v==(i<32768?(int32_t)i:(int32_t)i-65536));
    }
    int32_t v=99; assert(!decode(NULL,0,&v)&&v==99);
    puts("65536 signed decodes: PASS");
}

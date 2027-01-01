#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    for(unsigned v=0;v<256;++v) {
        uint8_t a[5]; make((uint16_t)(v*257U),a);
        for(size_t k=0;k<=5;++k) {
            uint8_t f[5]; memset(f,255,5); memcpy(f,a,k); uint16_t out=123;
            assert(recover(f,&out)==(k==5)); assert(out==(k==5?v*257U:123));
        }
    }
    puts("1536 record prefixes; commit marker validation: PASS");
    return 0;
}

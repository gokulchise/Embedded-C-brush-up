#include "module.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    for (unsigned a=0;a<256;++a) for (unsigned b=0;b<256;++b) {
        unsigned d=(a+256U-b)%256U;
        Order expected=d==0?SAME:d==128?AMBIGUOUS:d<128?NEWER:OLDER;
        assert(compare((uint8_t)a,(uint8_t)b)==expected);
    }
    assert(compare(0,255)==NEWER);
    puts("65536 generation pairs; half-range ambiguity: PASS");
    return 0;
}

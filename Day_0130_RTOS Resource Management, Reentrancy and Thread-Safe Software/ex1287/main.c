#include "module.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <threads.h>
#include <stdatomic.h>
int main(void)
{
    for(unsigned i=0;i<65536;++i)
    {
        uint8_t a[3],b[3];
        assert(encode((uint16_t)i,a)&&encode((uint16_t)(65535-i),b));
        assert(((unsigned)a[0]*256U+a[1])==i&&((unsigned)b[0]*256U+b[1])==65535-i);
        assert(a[2]==(a[0]^a[1])&&b[2]==(b[0]^b[1]));
    }
    puts("65536 independent encoding pairs: PASS");
    return 0;
}
